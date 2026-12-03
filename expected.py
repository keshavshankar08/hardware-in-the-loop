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
        8: {
        "seconds": 7,
        "inputs": [],
        "checks": [
            {"at": 0.5, "expect": {"bargraph1": ("bars", [0,1,0,1,0,1,0,1,0,1])},
             "prose": "Initially, LEDs 2, 4, 6, 8, 10 are on."},
            {"at": 3, "expect": {"bargraph1": ("bars", [1,0,1,0,1,0,1,0,1,0])},
             "prose": "After 2 seconds, LEDs 1, 3, 5, 7, 9 are on."},
            {"at": 5, "expect": {"bargraph1": ("bars", [0,1,0,1,0,1,0,1,0,1])},
             "prose": "After 4 seconds, the original pattern returns."},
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
    11: {
    "seconds": 8,
    "inputs": [],
    "checks": [
        {"at": 0.5, "expect": {"sevseg1": ("digit", "0")},
         "prose": "Display 0 during the first two seconds."},

        {"at": 2.5, "expect": {"sevseg1": ("digit", "A")},
         "prose": "Display A during the next two seconds."},

        {"at": 4.5, "expect": {"sevseg1": ("digit", "P")},
         "prose": "Display P during the final two seconds."},

        {"at": 6.5, "expect": {"sevseg1": ("digit", "0")},
         "prose": "Repeat the sequence, starting with 0."},
    ],
    },
    12: {
    "seconds": 20,
    "inputs": [
        {"press": "btn1", "at": 3},
        {"press": "btn1", "at": 7},
        {"press": "btn1", "at": 11},
        {"press": "btn1", "at": 15},
    ],
    "checks": [
        {"at": 1, "expect": {"sevseg1": ("digit", "0")},
         "prose": "Display starts at 0 before any button press."},

        {"after": 0, "plus": 1, "expect": {"sevseg1": ("digit", "3")},
         "prose": "First press increments by 3: display shows 3."},

        {"after": 1, "plus": 1, "expect": {"sevseg1": ("digit", "6")},
         "prose": "Second press increments by 3: display shows 6."},

        {"after": 2, "plus": 1, "expect": {"sevseg1": ("digit", "9")},
         "prose": "Third press increments by 3: display shows 9."},

        {"after": 3, "plus": 1, "expect": {"sevseg1": ("digit", "2")},
         "prose": "Fourth press increments by 3 and wraps: (9+3)%10 = 2."},
    ],
    },
    20: {
    "seconds": 16,
    "inputs": [],
    "checks": [
        {"at": 1.0, "expect": {"servo1": ("angle", 0)},
         "prose": "Servo starts at 0 degrees."},
        {"at": 3.0, "expect": {"servo1": ("angle", 10)},
         "prose": "After first 2s hold, moved to 10 degrees."},
        {"at": 5.0, "expect": {"servo1": ("angle", 20)},
         "prose": "After second 2s hold, moved to 20 degrees."},
        {"at": 9.0, "expect": {"servo1": ("angle", 40)},
         "prose": "Continuing sweep at 40 degrees."},
        {"at": 15.0, "expect": {"servo1": ("angle", 70)},
         "prose": "Later in sweep at 70 degrees, confirms ongoing increments."},
    ], 
    },
        21: {
        "seconds": 14,
        "inputs": [],
        "checks": [
            {"at": 1.0, "expect": {
                "servo1": ("angle", 0),
                "servo2": ("angle", 0),
                "servo3": ("angle", 0)},
             "prose": "All servos at 0 degrees during initialization hold."},
            {"at": 3.0, "expect": {
                "servo1": ("angle", 0),
                "servo2": ("angle", 45),
                "servo3": ("angle", 90)},
             "prose": "Sequence step 2: servo1=0, servo2=45, servo3=90."},
            {"at": 5.0, "expect": {
                "servo1": ("angle", 45),
                "servo2": ("angle", 90),
                "servo3": ("angle", 135)},
             "prose": "Sequence step 3: servo1=45, servo2=90, servo3=135."},
            {"at": 7.0, "expect": {
                "servo1": ("angle", 90),
                "servo2": ("angle", 135),
                "servo3": ("angle", 180)},
             "prose": "Sequence step 4: servo1=90, servo2=135, servo3=180."},
            {"at": 9.0, "expect": {
                "servo1": ("angle", 135),
                "servo2": ("angle", 180),
                "servo3": ("angle", 0)},
             "prose": "Sequence step 5: servo1=135, servo2=180, servo3 wraps to 0."},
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
        ],
    },
    35: {
        "seconds": 14,
        "notes": (
            "Slide potentiometer mapped to 0-99 displayed on two seven-segment "
            "displays via daisy-chained 74HC595 shift registers. sevseg1 shows "
            "the tens digit, sevseg2 shows the units digit. Three pot values "
            "are tested in a single run: minimum (00), maximum (99), and a mid "
            "value (47)."
        ),
        "inputs": [
            {"analog": "pot1", "at": 2, "value": 0},
            {"analog": "pot1", "at": 6, "value": 1023},
            {"analog": "pot1", "at": 10, "value": 483},
        ],
        "checks": [
            {"after": 0, "plus": 1.5,
             "expect": {"sevseg1": ("digit", "0"), "sevseg2": ("digit", "0")},
             "prose": "Pot at minimum: both displays show 0, reading 00."},
            {"after": 1, "plus": 1.5,
             "expect": {"sevseg1": ("digit", "9"), "sevseg2": ("digit", "9")},
             "prose": "Pot at maximum: both displays show 9, reading 99."},
            {"after": 2, "plus": 1.5,
             "expect": {"sevseg1": ("digit", "4"), "sevseg2": ("digit", "6")},
             "prose": "Pot at mid-range (~483/1023): displays show 46."},
        ],
    },
    77: {
        "seconds": 18,
        "notes": (
            "Button press increments a counter 0-9 displayed on a seven-segment "
            "display via a 74HC595 shift register. Two servos move to 0 degrees "
            "when the counter is even and 90 degrees when odd. Three presses are "
            "tested: 0->1 (odd, 90), 1->2 (even, 0), 2->3 (odd, 90)."
        ),
        "inputs": [
            {"press": "btn1", "at": 3, "hold_ms": 400},
            {"press": "btn1", "at": 7, "hold_ms": 400},
            {"press": "btn1", "at": 11, "hold_ms": 400},
        ],
        "checks": [
            {"at": 1,
             "expect": {"sevseg1": ("digit", "0"),
                        "servo1": ("angle", 0), "servo2": ("angle", 0)},
             "prose": "Init: display shows 0, both servos at 0 degrees (even)."},
            {"after": 0, "plus": 1.5,
             "expect": {"sevseg1": ("digit", "1"),
                        "servo1": ("angle", 90), "servo2": ("angle", 90)},
             "prose": "First press: display shows 1, servos move to 90 degrees (odd)."},
            {"after": 1, "plus": 1.5,
             "expect": {"sevseg1": ("digit", "2"),
                        "servo1": ("angle", 0), "servo2": ("angle", 0)},
             "prose": "Second press: display shows 2, servos return to 0 degrees (even)."},
            {"after": 2, "plus": 1.5,
             "expect": {"sevseg1": ("digit", "3"),
                        "servo1": ("angle", 90), "servo2": ("angle", 90)},
             "prose": "Third press: display shows 3, servos move to 90 degrees (odd)."},
        ],
    },
    90: {
        "seconds": 30,
        "notes": (
            "Three LEDs and two servos in a synchronized pattern. "
            "Phase 1: LED1 on while servo1 sweeps 0 to 180 degrees in 30-degree "
            "steps (2 s each). Phase 2: LED2 on while servo2 sweeps 180 to 0 "
            "degrees in 30-degree steps (2 s each). Phase 3: LED3 on for 2 s. "
            "Servos reset and the cycle repeats."
        ),
        "inputs": [],
        "checks": [
            {"at": 0.7,
             "expect": {"led1": ("level", 1),
                        "led2": ("level", 0),
                        "led3": ("level", 0),
                        "servo1": ("angle", 0),
                        "servo2": ("angle", 180)},
             "prose": "Phase 1 start: LED1 on, servo1 at 0 degrees, servo2 still at 180."},
            {"at": 13.0,
             "expect": {"led1": ("level", 0),
                        "led2": ("level", 1),
                        "led3": ("level", 0),
                        "servo1": ("angle", 180),
                        "servo2": ("angle", 180)},
             "prose": "Phase 2 start: servo1 reached 180, LED2 on as servo2 begins sweep down."},
            {"at": 24.5,
             "expect": {"led1": ("level", 0),
                        "led2": ("level", 0),
                        "led3": ("level", 1),
                        "servo1": ("angle", 180),
                        "servo2": ("angle", 0)},
             "prose": "Phase 3: both sweeps done, LED3 on for 2 seconds."},
        ],
    },
    10: {
        "seconds": 14,
        "notes": (
            "Ten LEDs, a slide potentiometer and a button. The pot sets how many "
            "LEDs are lit; the button reverses which end they light from. Bars are "
            "indexed A1 (pin 2) first to A10 (pin 11) last. The prose tests only "
            "say 'first LED off' / 'last LED off'; those hold with bar index 0 = A1 "
            "under the reference sketch. The low pot value is 256 (0.25) rather "
            "than the prose 0.2, because 0.2 x 1023 = 205 sits exactly on the "
            "1-to-2 LED boundary of map(v, 0, 1023, 0, 10); 256 is mid-band and "
            "gives two LEDs for any common rounding."
        ),
        "inputs": [
            {"analog": "pot1", "at": 2, "value": 256},
            {"press": "btn1", "at": 5},
            {"analog": "pot1", "at": 8, "value": 1023},
        ],
        "checks": [
            {"at": 1.0,
             "expect": {"bargraph1": ("bars", [0,0,0,0,0,0,0,0,0,0])},
             "prose": "Initial: all LEDs off."},
            {"after": 0, "plus": 1.5,
             "expect": {"bargraph1": ("bars", [0,0,0,0,0,0,0,0,1,1])},
             "prose": "Pot low: two LEDs lit from the A10 end, A1 (first bar) off."},
            {"after": 1, "plus": 1.0,
             "expect": {"bargraph1": ("bars", [1,1,0,0,0,0,0,0,0,0])},
             "prose": "After button press: order reversed, two LEDs from the A1 end, A10 (last bar) off."},
            {"after": 2, "plus": 3.0,
             "expect": {"bargraph1": ("bars", [1,1,1,1,1,1,1,1,1,1])},
             "prose": "Pot at maximum: all LEDs on regardless of order."},
        ],
    },
    124: {
        "seconds": 17,
        "notes": (
            "Seven-segment display via a 74HC595, two buttons and an LED. btn1 "
            "increments 0-9 with wrap, btn2 decrements with wrap, the LED is on "
            "for even numbers. The task text says the LED is off at power-on, but "
            "also that it is on for even numbers; EmbedBench's own test note "
            "resolves this as on, and the reference sketch lights it, so the "
            "initial check expects on. The benchmark presses three times within "
            "about two seconds; presses here are spaced 2 s apart, with a 4 s gap "
            "between the btn1 and btn2 groups so input jitter cannot reorder a "
            "check, and held 400 ms because the reference debounce is 150 ms."
        ),
        "inputs": [
            {"press": "btn1", "at": 2, "hold_ms": 400},
            {"press": "btn1", "at": 4, "hold_ms": 400},
            {"press": "btn1", "at": 6, "hold_ms": 400},
            {"press": "btn2", "at": 10, "hold_ms": 400},
            {"press": "btn2", "at": 12, "hold_ms": 400},
            {"press": "btn2", "at": 14, "hold_ms": 400},
        ],
        "checks": [
            {"at": 1.0,
             "expect": {"sevseg1": ("digit", "0"), "led1": ("level", 1)},
             "prose": "Initialization: display shows 0; 0 is even so the LED is on."},
            {"after": 2, "plus": 1.0,
             "expect": {"sevseg1": ("digit", "3"), "led1": ("level", 0)},
             "prose": "After three btn1 increments: display shows 3, odd, LED off."},
            {"after": 5, "plus": 1.0,
             "expect": {"sevseg1": ("digit", "0"), "led1": ("level", 1)},
             "prose": "After three btn2 decrements: display shows 0, even, LED on."},
        ],
    },
    103: {
        "seconds": 18,
        "notes": (
            "Two LEDs alternating every 2 s (led2 on first), a seven-segment display "
            "via a 74HC595 counting 0-9 every 2 s, and two servos sweeping in "
            "opposite directions (about 3.6 s per sweep) with a 2 s pause at each "
            "end. Checks sit inside the servo pauses so the servos are still. "
            "Follows the reference sketch; the benchmark's prose tests (e.g. display "
            "0 at 4.2 s) do not match its own reference. Check times set from the "
            "measured reference trace: each sits mid-way inside the overlap of a "
            "servo pause and an LED/digit period."
        ),
        "inputs": [],
        "checks": [
            {"at": 4.6,
             "expect": {"sevseg1": ("digit", "2"),
                        "led1": ("level", 0), "led2": ("level", 1),
                        "servo1": ("angle", 180), "servo2": ("angle", 0)},
             "prose": "First pause: display 2, led2 on, servo1 at 180, servo2 at 0."},
            {"at": 10.4,
             "expect": {"sevseg1": ("digit", "5"),
                        "led1": ("level", 1), "led2": ("level", 0),
                        "servo1": ("angle", 0), "servo2": ("angle", 180)},
             "prose": "Second pause: display 5, led1 on, servo1 back at 0, servo2 at 180."},
            {"at": 15.3,
             "expect": {"sevseg1": ("digit", "7"),
                        "led1": ("level", 1), "led2": ("level", 0),
                        "servo1": ("angle", 180), "servo2": ("angle", 0)},
             "prose": "Third pause: display 7, led1 on, servo1 at 180, servo2 at 0."},
        ],
    },
    37: {
        "seconds": 18,
        "notes": (
            "pot1 sets the digit (0-1023 -> 0-9), pot2 sets the servos "
            "(servo1 0-90, servo2 90-180; servo3 clamps to 180). The DUT runs on "
            "its regulator (~5.0 V) above the sampler (~4.8 V), so the simulated "
            "pots cannot reach a full-scale reading: no check needs pot at max, "
            "and the mid value 532 lands mid-band (digit 4, ~45/135 deg). "
            "servo3 follows the reference (180), not the prose tests (0)."
        ),
        "inputs": [
            {"analog": "pot1", "at": 2, "value": 532},
            {"analog": "pot2", "at": 7, "value": 532},
            {"analog": "pot1", "at": 12, "value": 0},
        ],
        "checks": [
            {"at": 1.0,
             "expect": {"sevseg1": ("digit", "0"),
                        "servo1": ("angle", 0), "servo2": ("angle", 90),
                        "servo3": ("angle", 180)},
             "prose": "Both pots at 0: display 0, servo1 0, servo2 90, servo3 180."},
            {"after": 0, "plus": 2.5,
             "expect": {"sevseg1": ("digit", "4"),
                        "servo1": ("angle", 0), "servo2": ("angle", 90),
                        "servo3": ("angle", 180)},
             "prose": "pot1 to mid: display 4, servos unchanged."},
            {"after": 1, "plus": 2.5,
             "expect": {"sevseg1": ("digit", "4"),
                        "servo1": ("angle", 45), "servo2": ("angle", 135),
                        "servo3": ("angle", 180)},
             "prose": "pot2 to mid: servo1 ~45, servo2 ~135, servo3 180; display stays 4."},
            {"after": 2, "plus": 2.5,
             "expect": {"sevseg1": ("digit", "0"),
                        "servo1": ("angle", 45), "servo2": ("angle", 135),
                        "servo3": ("angle", 180)},
             "prose": "pot1 back to 0: display 0, servos hold."},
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
