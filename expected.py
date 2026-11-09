"""What each circuit should actually do, written out so a program can check it.

The benchmark ships its tests as English prose and the executable versions are not
in the public release, so this is the missing half of the benchmark. The prose is
not gradeable: servo angles appear as 0, '0 degrees' and '0°' in different rows,
LEDs as 'on', 1 and 'brightness 255', and a quarter of the timestamps are phrases
like 'after first button press'. Each entry below carries the prose it came from so
the two can be checked against each other.

Checks:
    level    pin high or low, 0 or 1
    duty     PWM duty 0-255, needs tol
    angle    servo degrees 0-180, needs tol
    digit    character on a seven-segment display
    bars     ten 0/1 values for a bar graph
    rgb      three channel values 0-255, needs tol

Moments are either `at` seconds from the device's reset, or `after` a press index
with an optional `plus` offset.

Inputs are applied by the sampler, never by hand: `press` pulls the button's line
low for 150 ms, `analog` drives a potentiometer node to a 0-1023 level.
"""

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
}


# Tolerances by check kind, used when a check does not set its own.
DEFAULT_TOL = {"duty": 12.0, "angle": 5.0, "rgb": 12.0}

NEEDS_TOL = {"duty", "angle", "rgb"}


def for_case(case_id: int) -> dict | None:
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
    inputs = entry.get("inputs", [])
    if seconds <= 0:
        found.append("seconds must be positive")
    if not entry.get("checks"):
        found.append("no checks")

    for index, item in enumerate(inputs):
        target = item.get("press") or item.get("analog")
        if target not in known_parts:
            found.append(f"input {index} targets unknown part {target!r}")
        if "analog" in item and not 0 <= int(item.get("value", 0)) <= 1023:
            found.append(f"input {index} analog value is outside 0-1023")
        if float(item.get("at", -1)) < 0:
            found.append(f"input {index} has no valid time")

    for index, check in enumerate(entry.get("checks", [])):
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
