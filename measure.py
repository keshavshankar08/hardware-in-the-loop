"""Turning a trace into component values, grading, and feedback text."""

from dataclasses import dataclass, field

import expected
from common import CameraReport, Trace
from embedbench import Case
from fixture import PULSE, READ, Plan

# Which segments light for each character, in A-G order. The benchmark asks for
# letters as well as digits.
GLYPHS = {
    "0": (1, 1, 1, 1, 1, 1, 0), "1": (0, 1, 1, 0, 0, 0, 0),
    "2": (1, 1, 0, 1, 1, 0, 1), "3": (1, 1, 1, 1, 0, 0, 1),
    "4": (0, 1, 1, 0, 0, 1, 1), "5": (1, 0, 1, 1, 0, 1, 1),
    "6": (1, 0, 1, 1, 1, 1, 1), "7": (1, 1, 1, 0, 0, 0, 0),
    "8": (1, 1, 1, 1, 1, 1, 1), "9": (1, 1, 1, 1, 0, 1, 1),
    "A": (1, 1, 1, 0, 1, 1, 1), "b": (0, 0, 1, 1, 1, 1, 1),
    "C": (1, 0, 0, 1, 1, 1, 0), "d": (0, 1, 1, 1, 1, 0, 1),
    "E": (1, 0, 0, 1, 1, 1, 1), "F": (1, 0, 0, 0, 1, 1, 1),
    "H": (0, 1, 1, 0, 1, 1, 1), "L": (0, 0, 0, 1, 1, 1, 0),
    "P": (1, 1, 0, 0, 1, 1, 1), "U": (0, 1, 1, 1, 1, 1, 0),
    "-": (0, 0, 0, 0, 0, 0, 1), " ": (0, 0, 0, 0, 0, 0, 0),
}

SERVO_MIN_US, SERVO_MAX_US = 544.0, 2400.0


@dataclass(frozen=True)
class Check:
    part_id: str
    kind: str
    wanted: object
    got: object
    ok: bool
    detail: str = ""


@dataclass
class Result:
    case_id: int
    checks: list[list[Check]] = field(default_factory=list)
    notes: list[str] = field(default_factory=list)

    @property
    def passed(self) -> bool:
        return bool(self.checks) and all(all(c.ok for c in group) for group in self.checks)

    @property
    def passed_count(self) -> int:
        return sum(1 for group in self.checks if all(c.ok for c in group))

    @property
    def total(self) -> int:
        return len(self.checks)

    def summary(self) -> str:
        return f"{self.passed_count}/{self.total} checks passed"

    def failures(self) -> list[Check]:
        return [c for group in self.checks for c in group if not c.ok]


def read_value(kind: str, plan: Plan, trace: Trace, part_id: str, seconds: float):
    """What a component was doing at one moment, in the terms the check uses."""
    probes = plan.for_part(part_id)
    if not probes:
        return None, "no probe on this component"

    if kind in ("level", "duty"):
        pin = trace.pins.get(probes[0].sampler_pin)
        value = pin.value_at(seconds) if pin else None
        if value is None:
            return None, f"nothing recorded on {probes[0].signal} before {seconds:.2f}s"
        if kind == "level":
            return int(value > 127 if pin.samples else value), f"{probes[0].signal}={int(value)}"
        return float(value), f"{probes[0].signal} duty={value:.0f}/255"

    if kind == "angle":
        pin = trace.pins.get(probes[0].sampler_pin)
        pulse = pin.value_at(seconds) if pin else None
        if not pulse:
            return None, "no control pulse present"
        fraction = (pulse - SERVO_MIN_US) / (SERVO_MAX_US - SERVO_MIN_US)
        angle = max(0.0, min(180.0, fraction * 180.0))
        return angle, f"pulse={pulse:.0f}us -> {angle:.0f} deg"

    if kind == "digit":
        lit = []
        for probe in probes[:7]:
            pin = trace.pins.get(probe.sampler_pin)
            level = pin.value_at(seconds) if pin else None
            if level is None:
                return None, f"segment {probe.label} was not observed"
            # Common anode: a segment lights when its register output goes low.
            lit.append(0 if level else 1)
        pattern = tuple(lit)
        shown = "".join(n for n, on in zip("ABCDEFG", pattern) if on) or "none"
        for glyph, wanted in GLYPHS.items():
            if pattern == wanted:
                return glyph, f"segments {shown}"
        return None, f"segments {shown} match no character"

    if kind == "bars":
        levels = []
        for probe in probes[:10]:
            pin = trace.pins.get(probe.sampler_pin)
            level = pin.value_at(seconds) if pin else None
            levels.append(0 if level is None else int(level > 127 if pin.samples else level))
        return levels, f"pattern {levels}"

    if kind == "rgb":
        channels = []
        for probe in probes[:3]:
            pin = trace.pins.get(probe.sampler_pin)
            value = pin.value_at(seconds) if pin else None
            channels.append(0.0 if value is None else float(value))
        return channels, "rgb=({:.0f}, {:.0f}, {:.0f})".format(*channels)

    raise ValueError(f"unknown check kind {kind!r}")


def _moment(check: dict, entry: dict, trace: Trace) -> float:
    if "at" in check:
        return float(check["at"])
    index = int(check.get("after", 0))
    # Prefer the press the sampler actually reported over the one we scheduled.
    observed = trace.press_time(index)
    if observed is None:
        inputs = entry.get("inputs", [])
        observed = float(inputs[index]["at"]) if index < len(inputs) else 0.0
    return observed + float(check.get("plus", 0.0))


def grade(case: Case, plan: Plan, trace: Trace, entry: dict = None) -> Result:
    # The entry is passed in because inputs are jittered and scenarios vary per
    # attempt, so the authored version is not what ran.
    entry = entry if entry is not None else expected.for_case(case.id)
    if entry is None:
        return Result(case_id=case.id, notes=[f"no expected states for case {case.id}"])

    result = Result(case_id=case.id)
    if trace.notes:
        result.notes.append(trace.notes)
    if trace.silent:
        result.notes.append("no pin ever changed during the run")
    if any("at" in c for c in entry["checks"]) and not trace.timed_from_reset:
        result.notes.append(
            "this case checks absolute timestamps but the device was not reset at the "
            "start of the run, so those moments were measured against the wrong clock"
        )

    for check in entry["checks"]:
        seconds = _moment(check, entry, trace)
        group = []
        for part_id, spec in check["expect"].items():
            kind, wanted = spec[0], spec[1]
            tol = expected.tolerance(spec)
            got, detail = read_value(kind, plan, trace, part_id, seconds)

            if got is None:
                ok = False
            elif kind in ("duty", "angle"):
                ok = abs(float(got) - float(wanted)) <= tol
            elif kind == "rgb":
                ok = all(abs(float(a) - float(b)) <= tol for a, b in zip(got, wanted))
            elif kind == "bars":
                ok = list(got) == list(wanted)
            elif kind == "digit":
                ok = str(got) == str(wanted)
            else:
                ok = int(got) == int(wanted)

            group.append(Check(part_id, kind, wanted, got, ok, detail))
        result.checks.append(group)
    return result


def describe_trace(plan: Plan, trace: Trace) -> str:
    """What the device did, per pin, as fixed-size text.

    Run-length encoded and capped, so the block stays the same size whether the run
    was five seconds or thirty.
    """
    if trace.silent and trace.notes:
        return (
            "Measurement did not complete: " + trace.notes + ". The board may have "
            "stopped responding, which happens when a pin is switched far faster "
            "than the task requires."
        )
    if trace.silent:
        return "Measurement on the board recorded no activity at all on any pin."

    lines = []
    for probe in plan.observed():
        pin = trace.pins.get(probe.sampler_pin)
        name = f"{probe.part_id} {probe.label}".strip()

        if pin is None or (not pin.edges and not pin.samples):
            lines.append(f"- {name}: no change observed")
            continue

        if pin.overflow_count or pin.interrupt_entries:
            how_often = (
                f"as little as {pin.min_interval_us}us apart"
                if pin.min_interval_us else "too fast to measure the interval"
            )
            lines.append(
                f"- {name}: switched continuously, {how_often}, which is far faster "
                f"than the task needs. The pin is being written on every pass of "
                f"loop() rather than once per event."
            )
            continue

        all_spans = pin.intervals(until_s=trace.duration_s)

        # A pin that never changed is worth saying plainly: a single span reads as
        # a range, which looks like something happened when nothing did.
        if len(all_spans) == 1:
            only = all_spans[0]
            if probe.role == PULSE:
                state = f"a steady {only.value:.0f}us pulse"
            elif probe.role == READ:
                state = "high" if only.value else "low"
            else:
                state = f"{only.value:.0f}/255"
            lines.append(
                f"- {name}: {state} for the whole run, it never changed"
            )
            continue

        spans = all_spans[:10]
        if probe.role == PULSE:
            rendered = ", ".join(
                f"{s.value:.0f}us {s.start_s:.2f}-{s.end_s:.2f}s" for s in spans
            )
        elif probe.role == READ:
            rendered = ", ".join(s.describe(as_level=True) for s in spans)
        else:
            rendered = ", ".join(s.describe(as_level=False) for s in spans)
        if len(all_spans) > 10:
            rendered += f", and {len(all_spans) - 10} more changes"
        lines.append(f"- {name}: {rendered}")

    if trace.presses:
        applied = ", ".join(f"{t:.2f}s {what}" for t, what in trace.presses)
        lines.append(f"- inputs applied during the run: {applied}")

    return "Measured electrical activity on the board:\n" + "\n".join(lines)


def describe_camera(report: CameraReport) -> str:
    if not report.available:
        return "No usable camera observation was captured."
    return "Camera observation of the circuit:\n" + report.description.strip()


# Which Arduino libraries each component actually needs. Everything else in this
# benchmark is built in: a shift register uses shiftOut, a seven-segment display is
# driven pin by pin, a potentiometer is analogRead.
LIBRARIES = {"servo": "Servo.h"}


def libraries_for(case: Case) -> str:
    needed = sorted({
        LIBRARIES[part.kind] for part in case.components if part.kind in LIBRARIES
    })
    if not needed:
        return "No extra libraries are needed; everything this circuit uses is built in."
    joined = " and ".join(f'"{name}"' for name in needed)
    return f"The only library you need is {joined}."


BUILD_FEEDBACK = """The code failed to build. The compiler reported:

{errors}

Please fix the error and give the complete corrected sketch.
Note:
1. Your code should include void setup() and void loop() functions.
2. Your code should in code block : ```arduino ```
3. {libraries}
"""

# The closing note matters more than it looks. Without an explicit instruction to
# change something, a model at temperature 0 will regenerate its previous answer
# verbatim and the feedback has no effect at all. EmbedAgent carried the same line
# in their own repair prompt for the same reason.
BEHAVIOUR_FEEDBACK = """The code built and was uploaded to the board, but the circuit did not behave as the task requires.

{observation}

Compare that against what the task asks for and work out which part of your code produced it. Then give the complete corrected sketch.
Note:
1. Your previous sketch was wrong, so do not submit it again unchanged. Change the logic that produced the behaviour above.
2. Your code should include void setup() and void loop() functions.
3. Your code should in code block : ```arduino ```
4. {libraries}
"""


def build_feedback(errors: str, case: Case = None) -> str:
    libraries = libraries_for(case) if case else 'The only library you need is "Servo.h".'
    return BUILD_FEEDBACK.format(errors=errors, libraries=libraries)


def behaviour_feedback(condition: str, plan: Plan, trace: Trace,
                       camera: CameraReport, case: Case = None,
                       repeated_last: bool = False) -> str:
    """Compose only the observation this condition is entitled to see."""
    blocks = []
    if condition in ("A2", "A4") and trace is not None:
        blocks.append(describe_trace(plan, trace))
    if condition in ("A3", "A4") and camera is not None:
        blocks.append(describe_camera(camera))
    if not blocks:
        blocks.append("No observation of the circuit was available for this attempt.")
    if repeated_last:
        # Without this the loop reaches a fixed point: the same sketch produces the
        # same behaviour, which produces the same feedback, which produces the same
        # sketch. Saying so is information about its own output, not about the tests.
        blocks.append(
            "Note that your last reply repeated the previous sketch unchanged, so "
            "the circuit behaved exactly as before. A different approach is needed, "
            "not the same one again."
        )
    libraries = libraries_for(case) if case else 'The only library you need is "Servo.h".'
    return BEHAVIOUR_FEEDBACK.format(
        observation="\n\n".join(blocks), libraries=libraries
    )


def failure_category(case: Case, result: Result, trace: Trace, built: bool) -> str:
    """Why a case was never solved, for the results breakdown."""
    if not built:
        return "build_failure"
    if result is None or trace is None:
        return "not_observed"
    if result.passed:
        return "solved"
    if trace.silent and trace.notes:
        return "observation_failed"
    if trace.silent:
        return "no_activity"

    failures = result.failures()
    if all(check.got is None for check in failures):
        return "not_observed"

    has_button = any(part.kind == "pushbutton" for part in case.components)
    bouncing = any(
        pin.overflow_count or pin.interrupt_entries for pin in trace.pins.values()
    )
    if has_button and bouncing:
        return "debounce"
    if any(check.kind == "digit" for check in failures):
        return "segment_encoding"
    # A value that is right somewhere but wrong at the checked moment points at
    # sequencing rather than at the wrong value being computed.
    if {str(c.wanted) for c in failures} & {str(c.got) for c in failures}:
        return "timing"
    return "wrong_value"
