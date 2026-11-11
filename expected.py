"""What each circuit should do, written so a program can check it.

The benchmark ships its tests as prose and the executable versions are not public,
so these are authored by hand with the prose kept alongside.

Checks: level (0/1), duty (0-255, needs tol), angle (degrees, needs tol),
digit (a character), bars (ten 0/1), rgb (three channels, needs tol).

Moments are `at` seconds from reset, or `after` an input index with `plus` offset.
Inputs are applied by the sampler: `press` pulls a line low, `analog` drives a level.
A case may define `scenarios` instead of one inputs/checks pair; one is chosen per
attempt, which matters when an input carries a value as well as a moment.
"""

import random

import config

CASES = {
    19: {
        "seconds": 12,
        "inputs": [],
        "checks": [
            {"at": 0.6, "expect": {"led1": ("level", 1)},
             "prose": "0.5: led1 on. LED lit for the first second."},
            {"at": 2.5, "expect": {"led1": ("level", 0)},
             "prose": "2.5: led1 off. Off for two seconds."},
            {"at": 4.5, "expect": {"led1": ("level", 1)},
             "prose": "4.5: led1 on. On again for three seconds."},
            {"at": 7.5, "expect": {"led1": ("level", 0)},
             "prose": "Off for the final three seconds before repeating."},
        ],
    },

    1: {
        "seconds": 22,
        "inputs": [],
        "checks": [
            {"at": 1, "expect": {"led1": ("level", 0), "led2": ("level", 0)},
             "prose": "1: both off. Initialisation."},
            {"at": 6, "expect": {"led1": ("level", 1), "led2": ("level", 0)},
             "prose": "6: led1 on, led2 off. After five seconds."},
            {"at": 11, "expect": {"led1": ("level", 1), "led2": ("level", 1)},
             "prose": "11: both on. After ten seconds."},
            {"at": 16, "expect": {"led1": ("level", 0), "led2": ("level", 0)},
             "prose": "16: both off. Both turn off together at fifteen seconds."},
        ],
    },

    5: {
        "seconds": 14,
        # Three presses, spaced wide enough that a 2 s hold requirement is met
        # between them and any bounce has long settled.
        "inputs": [
            {"press": "k1", "at": 3},
            {"press": "k1", "at": 7},
            {"press": "k1", "at": 11},
        ],
        "checks": [
            {"at": 1, "expect": {"led1": ("level", 1)},
             "prose": "led1 on, k1 not pressed. The LED starts in the on state."},
            {"after": 0, "plus": 1, "expect": {"led1": ("level", 0)},
             "prose": "led1 off, k1 pressed once. First press turns it off."},
            {"after": 1, "plus": 1, "expect": {"led1": ("level", 1)},
             "prose": "led1 on, k1 pressed twice. Second press turns it on."},
            {"after": 2, "plus": 1, "expect": {"led1": ("level", 0)},
             "prose": "Third press turns it off, continuing the toggle."},
        ],
    },

    92: {
        "seconds": 16,
        "notes": (
            "Two potentiometers: pot1 sets the LED brightness, pot2 sets a "
            "threshold, and the LED only lights when pot1 exceeds pot2. The "
            "benchmark stores this case's tests under pot1_value and pot2_value "
            "rather than the usual keys, and its values are fractional positions "
            "from 0 to 1, so 1 means the wiper is at maximum. Three scenarios "
            "because a fixed pot value would let a model hardcode one brightness "
            "and never read the pin."
        ),
        "scenarios": [
            {
                "name": "pot1 above pot2",
                "inputs": [
                    {"analog": "pot1", "at": 2, "value": 1023},
                    {"analog": "pot2", "at": 2, "value": 0},
                ],
                "checks": [
                    {"after": 1, "plus": 1.5,
                     "expect": {"led1": ("duty", 255, 20)},
                     "prose": "pot1 at maximum and pot2 at zero: the LED lights at "
                              "the brightness pot1 sets."},
                ],
            },
            {
                "name": "pot1 below pot2",
                "inputs": [
                    {"analog": "pot1", "at": 2, "value": 250},
                    {"analog": "pot2", "at": 2, "value": 900},
                ],
                "checks": [
                    {"after": 1, "plus": 1.5,
                     "expect": {"led1": ("duty", 0, 20)},
                     "prose": "pot1 below pot2: the LED stays off."},
                ],
            },
            {
                "name": "pot1 part way above pot2",
                "inputs": [
                    {"analog": "pot1", "at": 2, "value": 760},
                    {"analog": "pot2", "at": 2, "value": 200},
                ],
                "checks": [
                    {"after": 1, "plus": 1.5,
                     "expect": {"led1": ("duty", 190, 25)},
                     "prose": "pot1 above pot2 but not at maximum: the LED lights at "
                              "a proportional brightness, not full."},
                ],
            },
        ],
    },
}


# Tolerances by check kind, used when a check does not set its own.
DEFAULT_TOL = {"duty": 12.0, "angle": 5.0, "rgb": 12.0}

NEEDS_TOL = {"duty", "angle", "rgb"}


def _scenario_for(entry: dict, attempt: int, seed: int) -> dict:
    scenarios = entry["scenarios"]
    chosen = scenarios[(seed + attempt - 1) % len(scenarios)]
    return {
        "seconds": entry["seconds"],
        "inputs": list(chosen.get("inputs", [])),
        "checks": list(chosen.get("checks", [])),
        "scenario": chosen.get("name", f"scenario {(seed + attempt - 1) % len(scenarios)}"),
    }


def _jittered(inputs: list[dict], seconds: float, attempt: int, seed: int) -> list[dict]:
    """Shift every input in time, by a different amount each attempt.

    The feedback tells the model when an input was applied, which is fair: someone
    at the bench sees their own finger press the button. Applying it at the same
    instant every run is not fair, because a model can then satisfy the checks with
    a clock and never read the pin at all. Moving it breaks that shortcut while
    leaving genuine input-reading code untouched.
    """
    if not inputs or config.INPUT_JITTER_S <= 0:
        return list(inputs)

    shuffle = random.Random(f"{seed}:{attempt}")
    moved = []
    previous = 0.0
    for item in inputs:
        base = float(item["at"])
        offset = shuffle.uniform(-config.INPUT_JITTER_S, config.INPUT_JITTER_S)
        # Keep the order and leave room before the end of the window.
        at = min(max(base + offset, previous + 0.5), seconds - 1.0)
        previous = at
        moved.append({**item, "at": round(at, 3)})
    return moved


def resolve(case_id: int, attempt: int = 1, seed: int = 0) -> dict | None:
    """The concrete inputs and checks for one attempt.

    Picks a scenario when the case has several, then jitters the input times.
    """
    entry = CASES.get(case_id)
    if entry is None:
        return None

    resolved = (
        _scenario_for(entry, attempt, seed)
        if entry.get("scenarios")
        else {
            "seconds": entry["seconds"],
            "inputs": list(entry.get("inputs", [])),
            "checks": list(entry.get("checks", [])),
            "scenario": "",
        }
    )
    resolved["inputs"] = _jittered(
        resolved["inputs"], resolved["seconds"], attempt, seed
    )
    return resolved


def for_case(case_id: int) -> dict | None:
    """The case as authored, before a scenario is picked or times are jittered."""
    return CASES.get(case_id)


def has(case_id: int) -> bool:
    return case_id in CASES


def problems(case_id: int, known_parts: set[str]) -> list[str]:
    """Check an entry is self-consistent before anything is run."""
    entry = CASES.get(case_id)
    if entry is None:
        return [f"no expected states written for case {case_id}"]

    found: list[str] = []
    seconds = float(entry.get("seconds", 0))
    if seconds <= 0:
        found.append("seconds must be positive")

    if entry.get("scenarios"):
        for index, scenario in enumerate(entry["scenarios"]):
            label = scenario.get("name", f"scenario {index}")
            found.extend(
                f"{label}: {problem}"
                for problem in _check_pair(
                    scenario.get("inputs", []), scenario.get("checks", []),
                    seconds, known_parts,
                )
            )
        return found

    inputs = entry.get("inputs", [])
    if not entry.get("checks"):
        found.append("no checks")

    found.extend(_check_pair(inputs, entry.get("checks", []), seconds, known_parts))
    return found


def _check_pair(inputs: list[dict], checks: list[dict], seconds: float,
                known_parts: set[str]) -> list[str]:
    """Validate one inputs-and-checks pair, whether top level or a scenario."""
    found: list[str] = []
    if not checks:
        found.append("no checks")

    for index, item in enumerate(inputs):
        target = item.get("press") or item.get("analog")
        if target not in known_parts:
            found.append(f"input {index} targets unknown part {target!r}")
        if "analog" in item and not 0 <= int(item.get("value", 0)) <= 1023:
            found.append(f"input {index} analog value is outside 0-1023")
        if float(item.get("at", -1)) < 0:
            found.append(f"input {index} has no valid time")

    for index, check in enumerate(checks):
        where = check.get("prose") or f"check {index}"
        if "at" not in check and "after" not in check:
            found.append(f"{where}: needs either at or after")
        if "at" in check and float(check["at"]) > seconds:
            found.append(f"{where}: at={check['at']} runs past seconds={seconds:g}")
        if "after" in check and not 0 <= int(check["after"]) < len(inputs):
            found.append(f"{where}: after={check['after']} has no matching input")
        if not check.get("expect"):
            found.append(f"{where}: no expectations")
        for part_id, value in check.get("expect", {}).items():
            if part_id not in known_parts:
                found.append(f"{where}: unknown part {part_id!r}")
            if not isinstance(value, tuple) or len(value) not in (2, 3):
                found.append(f"{where}: {part_id} should be (kind, value) or (kind, value, tol)")
                continue
            kind = value[0]
            if kind not in ("level", "duty", "angle", "digit", "bars", "rgb"):
                found.append(f"{where}: {part_id} has unknown check kind {kind!r}")
            if kind == "bars" and (not isinstance(value[1], list) or len(value[1]) != 10):
                found.append(f"{where}: {part_id} bars needs ten values")
            if kind == "rgb" and (not isinstance(value[1], (list, tuple)) or len(value[1]) != 3):
                found.append(f"{where}: {part_id} rgb needs three channels")
    return found


def tolerance(check_value: tuple) -> float:
    if len(check_value) == 3:
        return float(check_value[2])
    return DEFAULT_TOL.get(check_value[0], 0.0)
