"""The web interface.

    python app.py
"""

import threading

from fastapi import FastAPI, Form, HTTPException, Request
from fastapi.responses import HTMLResponse, JSONResponse, RedirectResponse
from fastapi.staticfiles import StaticFiles
from fastapi.templating import Jinja2Templates

import analyze
import board
import config
import expected
from common import RunState, read_json
from embedbench import build_prompt, load_case, load_cases
from fixture import build_notes, build_plan, wiring_steps

app = FastAPI(title="HIL")
app.mount("/static", StaticFiles(directory=config.ROOT / "static"), name="static")
templates = Jinja2Templates(directory=str(config.ROOT / "templates"))


state = RunState()
# Last reference-sketch check per case, so the result survives the redirect.
reference_checks: dict[int, dict] = {}
lock = threading.Lock()


def render(name: str, request: Request, **context) -> HTMLResponse:
    return templates.TemplateResponse(
        request=request, name=name, context={"config": config, **context}
    )


def case_status(case_id: int) -> dict:
    """What has been done for one case, across every model."""
    done = {}
    for name in config.MODELS:
        summary = read_json(config.RESULTS / name / f"case_{case_id:03d}" / "summary.json", {})
        if summary:
            done[name] = summary
    return done


@app.get("/", response_class=HTMLResponse)
def home(request: Request):
    rows = []
    for case_id in config.CASES:
        case = load_case(case_id)
        parts = {part.id for part in case.parts}
        rows.append({
            "case": case,
            "problems": expected.problems(case_id, parts),
            "has_expected": expected.has(case_id),
            "done": case_status(case_id),
        })
    return render("home.html", request, rows=rows)


def _boards_page(request: Request, error: str = "", note: str = "",
                 preview: bool = False) -> HTMLResponse:
    attached = []
    try:
        attached = board.list_boards()
    except board.BoardError as problem:
        error = error or str(problem)

    cameras, camera_error = [], ""
    try:
        import camera
        cameras = camera.list_cameras()
    except Exception as problem:
        camera_error = str(problem)

    firmware = ""
    try:
        firmware = board.firmware_version()
    except Exception:
        firmware = ""

    preview_path = config.ROOT / "static" / "preview.jpg"
    return render(
        "boards.html", request,
        attached=attached, cameras=cameras, error=error,
        camera_error=camera_error, cli_ok=board.cli_available(),
        firmware=firmware, flash_output=note,
        preview_url="/static/preview.jpg" if (preview and preview_path.exists()) else "",
    )


@app.get("/boards", response_class=HTMLResponse)
def boards(request: Request):
    return _boards_page(request)


@app.post("/boards/flash-sampler")
def flash_sampler(request: Request):
    try:
        _, sampler_port = board.resolve_ports()
        ok, message = board.flash_sampler(sampler_port)
    except board.BoardError as problem:
        return _boards_page(request, error=str(problem))
    return _boards_page(
        request,
        error="" if ok else f"flashing the sampler on {sampler_port} failed",
        note=message,
    )


@app.post("/camera/select")
def select_camera(index: int = Form(0), enabled: bool = Form(False),
                  exposure: int = Form(-6), fraction: float = Form(0.25)):
    config.save_setting("CAMERA_INDEX", int(index))
    config.save_setting("CAMERA_ENABLED", bool(enabled))
    config.save_setting("CAMERA_EXPOSURE", int(exposure))
    config.save_setting("BLOCK_CHANGE_FRACTION", max(0.02, min(1.0, float(fraction))))
    return RedirectResponse("/boards", status_code=303)


@app.post("/camera/rescan")
def rescan_cameras(request: Request):
    import camera

    try:
        found = camera.list_cameras(refresh=True)
    except Exception as problem:
        return _boards_page(request, error=str(problem))
    return _boards_page(request, note=f"{len(found)} camera(s) found")


@app.post("/camera/preview")
def camera_preview(request: Request):
    """Grab one still so the camera can be aimed before a run."""
    import camera

    try:
        camera.grab_still(config.ROOT / "static" / "preview.jpg")
        message = f"preview captured from camera {config.CAMERA_INDEX}"
        error = ""
    except Exception as problem:
        message, error = str(problem), "the camera could not be opened"
    return _boards_page(request, error=error, note=message, preview=True)


@app.post("/camera/test")
def camera_test(request: Request, seconds: float = Form(6.0)):
    """Watch for a few seconds and report what the detector found.

    Wave a hand over the board, or flash an LED by hand, and this says whether the
    detector would have noticed.
    """
    import camera

    recorder = camera.Recorder(seconds, config.LOGS / "camera_test")
    recorder.start()
    recorder.wait()

    if recorder.error:
        return _boards_page(request, error=recorder.error, note="", preview=False)

    lines = [
        f"{recorder.frames_seen} frames in {seconds:g}s "
        f"({recorder.frames_seen / max(seconds, 0.1):.0f} fps)",
        f"{len(recorder.events)} event(s) detected",
    ]
    for event in recorder.events:
        lines.append(
            f"  t={event.time_s:.2f}s  brightened {event.brightened} px, "
            f"darkened {event.darkened} px"
        )
    if recorder.first_frame is not None:
        import cv2
        cv2.imwrite(str(config.ROOT / "static" / "preview.jpg"), recorder.first_frame)
    if not recorder.events:
        lines.append(
            "Nothing triggered. Lower BLOCK_CHANGE_FRACTION, or check that the "
            "camera is actually pointed at the board."
        )
    return _boards_page(request, error="", note="\n".join(lines), preview=True)


@app.post("/boards/ping")
def ping(request: Request):
    try:
        _, sampler_port = board.resolve_ports()
        ok, message = board.ping_sampler(sampler_port)
    except board.BoardError as problem:
        ok, message = False, str(problem)
    return _boards_page(
        request, error="" if ok else "the sampler did not answer", note=message
    )


@app.get("/case/{case_id}", response_class=HTMLResponse)
def case_page(request: Request, case_id: int):
    case = load_case(case_id)
    try:
        plan = build_plan(case, config.PIN_MODE)
    except ValueError as problem:
        return render("case.html", request, case=case, plan=None, steps=[], notes=[],
                      entry=None, problems=[], prompt="", done={}, reference=None,
                      plan_error=str(problem))
    parts = {part.id for part in case.parts}
    return render(
        "case.html", request,
        case=case, plan=plan, plan_error="",
        steps=wiring_steps(case, plan),
        notes=build_notes(case),
        entry=expected.for_case(case_id),
        problems=expected.problems(case_id, parts),
        prompt=build_prompt(case, plan.wires),
        done=case_status(case_id),
        reference=reference_checks.get(case_id),
    )


@app.post("/case/{case_id}/reference")
def verify_reference(request: Request, case_id: int):
    """Flash the benchmark's own solution and grade it, to prove the rig."""
    from experiment import check_with_reference

    try:
        ports = board.resolve_ports()
        outcome = check_with_reference(case_id, ports, on_progress=state.say)
    except board.BoardError as problem:
        outcome = {"ok": False, "stage": "boards", "detail": str(problem)}
    reference_checks[case_id] = outcome
    return RedirectResponse(f"/case/{case_id}", status_code=303)


@app.post("/run/cancel")
def cancel_run(case_id: int = Form(0)):
    state.request_cancel()
    return RedirectResponse(f"/run/{case_id or state.case_id or ''}", status_code=303)


@app.get("/run/status")
def run_status():
    return JSONResponse(state.snapshot())


@app.get("/run/{case_id}", response_class=HTMLResponse)
def run_page(request: Request, case_id: int):
    case = load_case(case_id)
    parts = {part.id for part in case.parts}
    return render(
        "run.html", request,
        case=case,
        problems=expected.problems(case_id, parts),
        done=case_status(case_id),
        state=state,
    )


@app.post("/run/{case_id}/start")
def start_run(case_id: int, model: str = Form(config.DEFAULT_MODEL),
              conditions: list[str] = Form(default=[]), redo: bool = Form(False)):
    with lock:
        if state.busy:
            raise HTTPException(status_code=409, detail="a run is already going")
        state.start(case_id, model)

    chosen = conditions or config.CONDITIONS
    thread = threading.Thread(
        target=_execute, args=(case_id, model, chosen, redo), daemon=True
    )
    thread.start()
    return RedirectResponse(f"/run/{case_id}", status_code=303)


@app.get("/results", response_class=HTMLResponse)
def results(request: Request):
    return render("results.html", request, rows=analyze.load_results(),
                  report="", csv_path="")


@app.post("/results/analyze")
def results_analyze(request: Request):
    rows = analyze.load_results()
    return render("results.html", request, rows=rows,
                  report=analyze.report(rows) if rows else "no runs recorded",
                  csv_path="")


@app.post("/results/csv")
def results_csv(request: Request):
    path = analyze.write_csv()
    return render("results.html", request, rows=analyze.load_results(),
                  report="", csv_path=str(path))


def _execute(case_id: int, model_name: str, conditions: list[str], redo: bool) -> None:
    """Run one case in a worker thread, reporting progress into State."""
    try:
        from experiment import Runner
        from model import LanguageModel, VisionModel

        needs_hardware = any(condition in ("A2", "A3", "A4") for condition in conditions)
        ports = None
        if needs_hardware:
            ports = board.resolve_ports()
            state.say(f"device on {ports[0]}, sampler on {ports[1]}")

        vlm = None
        if config.CAMERA_ENABLED and any(c in ("A3", "A4") for c in conditions):
            vlm = VisionModel()

        state.say(f"loading {model_name}")
        runner = Runner(
            model=LanguageModel(model_name),
            model_name=model_name,
            ports=ports,
            vlm=vlm,
            pin_mode=config.PIN_MODE,
            on_progress=state.say,
            should_stop=lambda: state.cancelling,
        )
        outcomes = runner.run_case(case_id, conditions, redo=redo)
        state.outcomes = [{
            "condition": outcome.condition,
            "status": outcome.status,
            "solved": outcome.solved,
            "build_attempts": outcome.build_attempts,
            "behaviour_attempts": outcome.behaviour_attempts,
            "checks": f"{outcome.checks_passed}/{outcome.checks_total}",
            "category": outcome.category,
            "seconds": round(outcome.timing.total_s, 1),
            "note": outcome.note,
        } for outcome in outcomes]
        state.say("cancelled" if state.cancelling else "finished")
        state.finish()
    except Exception as error:
        state.finish(f"{type(error).__name__}: {error}")


if __name__ == "__main__":
    import uvicorn

    for directory in (config.RESULTS, config.LOGS, config.WORKSPACE):
        directory.mkdir(parents=True, exist_ok=True)
    print("HIL running at http://127.0.0.1:8000")
    uvicorn.run(app, host="127.0.0.1", port=8000, log_level="warning")
