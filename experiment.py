"""The experiment loop.

Two stages. The build gate generates and repairs against compiler errors until the
sketch compiles; nothing reaches the board before it does. The behavioural loop
then flashes, exercises the circuit, observes it, and feeds the observation back.

The build gate runs once per case and every condition forks from its output. With
greedy decoding the first generation is byte-identical anyway, so this costs
nothing and makes the comparison exactly paired.

Results are written as they happen and a finished condition is never redone, so a
crashed or interrupted session picks up where it left off.
"""

import time
import traceback
from dataclasses import dataclass, field
from pathlib import Path

import board
import config
import expected
import measure
from common import CameraReport, append_jsonl, now, read_json, write_json
from embedbench import Case, initial_messages, load_case
from fixture import Plan, build_plan


@dataclass
class Timing:
    generate_s: float = 0.0
    build_s: float = 0.0
    upload_s: float = 0.0
    observe_s: float = 0.0
    camera_s: float = 0.0

    @property
    def total_s(self) -> float:
        return self.generate_s + self.build_s + self.upload_s + self.observe_s + self.camera_s


@dataclass
class Outcome:
    condition: str
    status: str  # solved, build_failed, behaviour_failed, error
    build_attempts: int = 0
    behaviour_attempts: int = 0
    checks_passed: int = 0
    checks_total: int = 0
    category: str = ""
    prompt_tokens: int = 0
    reply_tokens: int = 0
    timing: Timing = field(default_factory=Timing)
    note: str = ""

    @property
    def solved(self) -> bool:
        return self.status == "solved"


@dataclass
class Gate:
    """Result of the stage that must pass before anything reaches the board."""

    ok: bool
    messages: list[dict] = field(default_factory=list)
    sketch: str = ""
    sketch_dir: Path | None = None
    build_dir: Path | None = None
    attempts: int = 0
    first_try: bool = False
    generate_s: float = 0.0
    build_s: float = 0.0
    prompt_tokens: int = 0
    reply_tokens: int = 0
    note: str = ""


def run_dir(model_name: str, case_id: int) -> Path:
    return config.RESULTS / model_name / f"case_{case_id:03d}"


def _log(path: Path, message: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("a", encoding="utf-8") as handle:
        handle.write(f"[{now()}] {message}\n")


class Cancelled(Exception):
    """Raised at a stage boundary when the interface asks the run to stop."""


class Runner:
    def __init__(self, model, model_name: str, ports: tuple[str, str] = None,
                 vlm=None, pin_mode: str = "keep", on_progress=None,
                 should_stop=None) -> None:
        self.model = model
        self.model_name = model_name
        self.ports = ports
        self.vlm = vlm
        self.pin_mode = pin_mode
        self.on_progress = on_progress or (lambda message: None)
        self.should_stop = should_stop or (lambda: False)
        self.log_path = config.LOGS / f"{model_name}.out"

    def say(self, message: str) -> None:
        _log(self.log_path, message)
        self.on_progress(message)

    def checkpoint(self) -> None:
        """Stop here if cancellation was asked for.

        Checked between stages rather than inside them: generation and observation
        both block, so the longest wait after pressing cancel is one generation.
        """
        if self.should_stop():
            raise Cancelled()

    @property
    def has_hardware(self) -> bool:
        return self.ports is not None

    def _generate(self, messages: list[dict]) -> tuple[str, object]:
        reply = self.model.generate(messages)
        try:
            return board.extract_sketch(reply.text), reply
        except board.BoardError:
            return "", reply

    def build_gate(self, case: Case, plan: Plan, out: Path) -> Gate:
        messages = initial_messages(case, plan.wires)
        name = f"case_{case.id:03d}"
        gate = Gate(ok=False, messages=messages)

        for attempt in range(1, config.BUILD_ATTEMPTS + 1):
            self.checkpoint()
            self.say(f"build gate {attempt}/{config.BUILD_ATTEMPTS}: generating")
            sketch, reply = self._generate(messages)
            gate.generate_s += reply.seconds
            gate.prompt_tokens += reply.prompt_tokens
            gate.reply_tokens += reply.reply_tokens
            gate.attempts = attempt

            if not sketch:
                gate.note = "the model produced no code block"
                messages = messages + [
                    {"role": "assistant", "content": "(no code block)"},
                    {"role": "user", "content":
                        "No Arduino code block was found in your reply. Give the "
                        "complete sketch inside a ```arduino code block."},
                ]
                continue

            (out / "gate").mkdir(parents=True, exist_ok=True)
            (out / "gate" / f"attempt_{attempt}.ino").write_text(sketch, encoding="utf-8")
            if reply.reasoning:
                (out / "gate" / f"attempt_{attempt}_reasoning.txt").write_text(
                    reply.reasoning, encoding="utf-8")

            self.say(f"build gate {attempt}: compiling")
            sketch_dir = board.write_sketch(name, sketch)
            result = board.compile_sketch(sketch_dir)
            gate.build_s += result.seconds

            if result.ok:
                self.say(f"build gate passed on attempt {attempt}")
                gate.ok = True
                gate.first_try = attempt == 1
                gate.sketch = sketch
                gate.sketch_dir = sketch_dir
                gate.build_dir = result.build_dir
                gate.messages = messages + [
                    {"role": "assistant", "content": f"```arduino\n{sketch}\n```"}
                ]
                return gate

            self.say(f"build gate {attempt}: {len(result.errors)} compiler error(s)")
            feedback = measure.build_feedback(result.report())
            (out / "gate" / f"attempt_{attempt}_feedback.txt").write_text(feedback, encoding="utf-8")
            messages = messages + [
                {"role": "assistant", "content": f"```arduino\n{sketch}\n```"},
                {"role": "user", "content": feedback},
            ]

        gate.messages = messages
        gate.note = gate.note or "the build budget ran out"
        self.say("build gate never compiled")
        return gate

    def _observe(self, condition: str, case: Case, plan: Plan, entry: dict,
                 out: Path, attempt: int, timing: Timing):
        """Collect whatever this attempt needs.

        The trace is always collected when hardware is present, even for the camera
        condition, because grading comes from it either way.
        """
        recorder = None
        wants_camera = condition in ("A3", "A4") and config.CAMERA_ENABLED

        if wants_camera:
            import camera as camera_module
            recorder = camera_module.Recorder(
                entry["seconds"], out / condition / f"attempt_{attempt}" / "frames"
            )

        started = time.monotonic()
        with board.Sampler(self.ports[1]) as sampler:
            # The recorder starts when the device leaves reset, so both observers
            # cover the same run. A separate camera pass would see a circuit with no
            # inputs applied, which for a button task means nothing happening at all.
            trace = sampler.run(plan, entry, on_start=recorder.start if recorder else None)
        timing.observe_s += time.monotonic() - started

        camera = None
        if recorder is not None:
            recorder.wait()
            started = time.monotonic()
            camera = camera_module.describe(recorder, case, self.vlm)
            timing.camera_s += time.monotonic() - started
            self.say(
                f"camera: {len(recorder.events)} event(s) from "
                f"{recorder.frames_seen} frames"
            )
        return trace, camera

    def run_condition(self, condition: str, case: Case, plan: Plan, gate: Gate, out: Path) -> Outcome:
        entry = expected.for_case(case.id)
        timing = Timing(generate_s=gate.generate_s, build_s=gate.build_s)
        outcome = Outcome(
            condition=condition,
            status="build_failed",
            build_attempts=gate.attempts,
            prompt_tokens=gate.prompt_tokens,
            reply_tokens=gate.reply_tokens,
            timing=timing,
        )

        # A0 does not repair at all, so it only counts as built if the very first
        # generation compiled.
        if condition == "A0" and not gate.first_try:
            outcome.note = "the first generation did not compile and A0 does not repair"
            outcome.category = "build_failure"
            return outcome
        if not gate.ok:
            outcome.note = gate.note
            outcome.category = "build_failure"
            return outcome

        if not self.has_hardware:
            outcome.status = "behaviour_failed"
            outcome.note = "no hardware attached, so behaviour was not checked"
            outcome.category = "not_observed"
            return outcome

        messages = list(gate.messages)
        sketch_dir, build_dir = gate.sketch_dir, gate.build_dir
        build_attempts = gate.attempts
        result = None
        trace = None

        # A0 and A1 stop here. They are still flashed and checked so they sit on the
        # same scale as the rest, but they never see behavioural feedback.
        budget = config.BEHAVIOR_ATTEMPTS if condition in ("A2", "A3", "A4") else 1

        for attempt in range(1, budget + 1):
            self.checkpoint()
            # Written before the upload so each folder holds what that attempt ran,
            # rather than what the next attempt would run.
            attempt_dir = out / condition / f"attempt_{attempt}"
            attempt_dir.mkdir(parents=True, exist_ok=True)
            flashed = next(Path(sketch_dir).glob("*.ino"), None)
            if flashed is not None:
                (attempt_dir / "sketch.ino").write_text(
                    flashed.read_text(encoding="utf-8"), encoding="utf-8")
            self.say(f"{condition} attempt {attempt}/{budget}: uploading")
            started = time.monotonic()
            uploaded, upload_note = board.upload_sketch(
                sketch_dir, self.ports[0], build_dir=build_dir)
            timing.upload_s += time.monotonic() - started
            if not uploaded:
                self.say(f"upload failed: {upload_note.splitlines()[0] if upload_note else ''}")
                outcome.status = "error"
                outcome.note = f"upload to the board failed. {upload_note}"
                outcome.category = "not_observed"
                return outcome

            self.say(f"{condition} attempt {attempt}: observing for {entry['seconds']}s")
            trace, camera = self._observe(condition, case, plan, entry, out, attempt, timing)
            result = measure.grade(case, plan, trace)
            outcome.behaviour_attempts = attempt
            outcome.checks_passed = result.passed_count
            outcome.checks_total = result.total

            write_json(attempt_dir / "trace.json", trace)
            write_json(attempt_dir / "result.json", result)
            if camera and camera.description:
                (attempt_dir / "camera.txt").write_text(camera.description, encoding="utf-8")

            if result.passed:
                self.say(f"{condition} solved on attempt {attempt}")
                outcome.status = "solved"
                outcome.category = "solved"
                outcome.timing = timing
                return outcome

            self.say(f"{condition} attempt {attempt}: {result.summary()}")
            if attempt == budget:
                break

            feedback = measure.behaviour_feedback(condition, plan, trace, camera)
            (attempt_dir / "feedback.txt").write_text(feedback, encoding="utf-8")
            messages = messages + [{"role": "user", "content": feedback}]

            self.checkpoint()
            self.say(f"{condition} attempt {attempt}: regenerating")
            sketch, reply = self._generate(messages)
            timing.generate_s += reply.seconds
            outcome.prompt_tokens += reply.prompt_tokens
            outcome.reply_tokens += reply.reply_tokens
            if not sketch:
                outcome.status = "error"
                outcome.note = "the model produced no code block"
                break

            messages = messages + [{"role": "assistant", "content": f"```arduino\n{sketch}\n```"}]
            if reply.reasoning:
                (attempt_dir / "reasoning.txt").write_text(reply.reasoning, encoding="utf-8")

            # A revision has to clear the build gate again before it can be flashed.
            sketch_dir = board.write_sketch(f"case_{case.id:03d}", sketch)
            rebuild = board.compile_sketch(sketch_dir)
            timing.build_s += rebuild.seconds
            repairs = 0
            while not rebuild.ok and repairs < config.BUILD_ATTEMPTS:
                repairs += 1
                build_attempts += 1
                self.say(f"{condition} attempt {attempt}: revision did not compile, repairing")
                messages = messages + [
                    {"role": "user", "content": measure.build_feedback(rebuild.report())}
                ]
                sketch, reply = self._generate(messages)
                timing.generate_s += reply.seconds
                if not sketch:
                    break
                messages = messages + [
                    {"role": "assistant", "content": f"```arduino\n{sketch}\n```"}
                ]
                sketch_dir = board.write_sketch(f"case_{case.id:03d}", sketch)
                rebuild = board.compile_sketch(sketch_dir)
                timing.build_s += rebuild.seconds

            if not rebuild.ok:
                outcome.status = "build_failed"
                outcome.note = "a revision never compiled again"
                outcome.category = "build_failure"
                outcome.build_attempts = build_attempts
                outcome.timing = timing
                return outcome
            build_dir = rebuild.build_dir

        outcome.status = outcome.status if outcome.status == "error" else "behaviour_failed"
        outcome.build_attempts = build_attempts
        outcome.category = measure.failure_category(case, result, trace, built=True)
        outcome.timing = timing
        return outcome

    def run_case(self, case_id: int, conditions: list[str] = None, redo: bool = False) -> list[Outcome]:
        conditions = conditions or config.CONDITIONS
        case = load_case(case_id)
        plan = build_plan(case, self.pin_mode)
        out = run_dir(self.model_name, case_id)
        out.mkdir(parents=True, exist_ok=True)

        summary_path = out / "summary.json"
        done = {} if redo else (read_json(summary_path, {}) or {})
        todo = [c for c in conditions if c not in done]
        if not todo:
            self.say(f"case {case_id} already complete for {self.model_name}")
            return []

        write_json(out / "plan.json", plan)
        write_json(out / "expected.json", expected.for_case(case_id))

        self.say(f"case {case_id} ({case.summary()}) with {self.model_name}")
        try:
            gate = self.build_gate(case, plan, out)
        except Cancelled:
            self.say("cancelled during the build gate, nothing recorded")
            return []

        outcomes = []
        for condition in todo:
            if self.should_stop():
                self.say(f"stopped before {condition}")
                break
            self.say(f"condition {condition}: {config.CONDITION_LABEL[condition]}")
            try:
                outcome = self.run_condition(condition, case, plan, gate, out)
            except Cancelled:
                # Nothing is written for this condition, so a later run picks it up.
                self.say(f"{condition} cancelled, nothing recorded for it")
                break
            except Exception as error:
                self.say(f"condition {condition} failed: {error}")
                (out / f"{condition}_error.txt").write_text(
                    traceback.format_exc(), encoding="utf-8")
                outcome = Outcome(condition=condition, status="error", note=str(error))

            outcomes.append(outcome)
            done[condition] = {
                "status": outcome.status,
                "build_attempts": outcome.build_attempts,
                "behaviour_attempts": outcome.behaviour_attempts,
                "checks_passed": outcome.checks_passed,
                "checks_total": outcome.checks_total,
                "category": outcome.category,
                "prompt_tokens": outcome.prompt_tokens,
                "reply_tokens": outcome.reply_tokens,
                "seconds": round(outcome.timing.total_s, 1),
                "note": outcome.note,
                "finished": now(),
            }
            # Written after every condition so an interrupted session resumes here.
            write_json(summary_path, done)
            append_jsonl(config.LOGS / "attempts.jsonl", {
                "model": self.model_name, "case": case_id, **done[condition]
            })

        return outcomes


def check_with_reference(case_id: int, ports: tuple[str, str], pin_mode: str = None,
                         on_progress=None) -> dict:
    """Flash the benchmark's own solution and grade it.

    This proves the rig rather than the model. The reference passes in the
    benchmark, so if it fails here the fault is wiring, the probe plan, the sampler
    or the expected states, and any later model result would be untrustworthy.
    """
    say = on_progress or (lambda message: None)
    case = load_case(case_id)
    plan = build_plan(case, pin_mode or config.PIN_MODE)
    entry = expected.for_case(case_id)
    if entry is None:
        return {"ok": False, "stage": "expected", "detail": f"no expected states for case {case_id}"}
    if not case.reference_sketch.strip():
        return {"ok": False, "stage": "reference", "detail": "this case ships no reference sketch"}

    say("compiling the benchmark's reference sketch")
    sketch_dir = board.write_sketch(f"reference_{case_id:03d}", case.reference_sketch)
    build = board.compile_sketch(sketch_dir)
    if not build.ok:
        return {"ok": False, "stage": "compile", "detail": build.report(),
                "sketch": case.reference_sketch}

    say("uploading to the device under test")
    uploaded, note = board.upload_sketch(sketch_dir, ports[0], build_dir=build.build_dir)
    if not uploaded:
        return {"ok": False, "stage": "upload", "detail": note, "sketch": case.reference_sketch}

    say(f"observing for {entry['seconds']}s")
    with board.Sampler(ports[1]) as sampler:
        trace = sampler.run(plan, entry)

    result = measure.grade(case, plan, trace)
    out = run_dir("_reference", case_id)
    out.mkdir(parents=True, exist_ok=True)
    write_json(out / "trace.json", trace)
    write_json(out / "result.json", result)

    say(f"reference sketch: {result.summary()}")
    return {
        "ok": result.passed,
        "stage": "graded",
        "summary": result.summary(),
        "detail": "\n".join(result.notes),
        "observed": measure.describe_trace(plan, trace),
        "checks": [
            {
                "moment": (f"t={check['at']}s" if "at" in check
                           else f"after input {check['after']}"),
                "prose": check.get("prose", ""),
                "rows": [
                    {"part": c.part_id, "wanted": str(c.wanted), "got": str(c.got),
                     "ok": c.ok, "detail": c.detail}
                    for c in group
                ],
            }
            for check, group in zip(entry["checks"], result.checks)
        ],
        "sketch": case.reference_sketch,
    }
