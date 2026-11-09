"""Reading EmbedBench.json and building the prompt EmbedAgent used.

Two quirks in the published data. The diagram field is a JSON string wrapping a
Python repr, so it needs decoding twice. And the task text says "Arduino (uno)"
even though the pins are a Mega's, which their own inference script patches with a
blunt substitution; we do the same so the prompt matches theirs.
"""

import ast
import json
from dataclasses import dataclass, field
from functools import lru_cache
from pathlib import Path

PLATFORM = "Arduino Mega"
BOARD_TYPE = "wokwi-arduino-mega"

POWER_PINS = frozenset(
    {"5V", "3.3V", "3V3", "VIN", "GND"} | {f"GND.{n}" for n in range(1, 9)}
)

# Order matters: the prompt lists component descriptions in this sequence.
COMPONENT_ORDER = [
    "led", "pushbutton", "rgb-led", "7segment", "led-bar-graph",
    "slide-potentiometer", "resistor", "74hc595", "servo",
]

NAMES = {
    "led": "LED", "pushbutton": "Pushbutton", "rgb-led": "RGB LED",
    "7segment": "Seven segment display", "led-bar-graph": "LED bar graph",
    "slide-potentiometer": "Slide potentiometer", "resistor": "Resistor",
    "74hc595": "74HC595 shift register", "servo": "Servo",
    "arduino-mega": "Arduino Mega",
}

# Reproduced verbatim from EmbedAgent so the model sees what their numbers were
# produced with. Changing this text invalidates the comparison.
COMPONENT_INFO = {
    "led": """type: led
pins: 
`A`: The positive pin of the LED. 
`C`: The negative pin of the LED.""",
    "pushbutton": """type: pushbutton
pins: 
`1.l` / `1.r`: First contact (left and right pins).
`2.l` / `2.r`: Second contact (left and right pins).
usage:
Connect one pin of the first contact (e.g., `1.r` or `1.l`) to a digital pin configured as INPUT_PULLUP.
Connect one pin of the second contact (e.g., `2.r` or `2.l`) to the ground (GND).
The digital pin will read LOW when the button is pressed and HIGH when the button is not pressed.
Note:
When using the pushbutton, consider adding debouncing to handle the **0.15-second** press duration and avoid false triggers caused by mechanical vibrations.
""",
    "rgb-led": """type: rgb-led
pins: 
`R`: Controls the brightness of the red LED.
`G`: Controls the brightness of the green LED.
`B`: Controls the brightness of the blue LED.
`COM`: Common pin, connected to the circuit's ground (cathode)""",
    "7segment": """type: 7segment
pins: 
`A`: Top segment
`B`: Top-right segment
`C`: Bottom-right segment
`D`: Bottom segment
`E`: Bottom-left segment
`F`: Top-left segment
`G`: Middle segment
`DP`: Dot LED
`COM.1` / `COM.2`: Common anode pins for connecting to power supply. (anode)""",
    "led-bar-graph": """type: led-bar-graph
pins: 
`A1` to `A10`: Anode (positive pin) of LED
`C1` to `C10`: Cathode (negative pin) of LED""",
    "slide-potentiometer": """type: slide-potentiometer
pins: 
`GND`: Ground
`SIG`: Output, connect to an analog input pin
`VCC`: Supply voltage
attributes:
value: the value of the potentiometer is between 0 and 1023.""",
    "resistor": """type: resistor
pins: 
`1`: First pin of the resistor. It connects to one point in the circuit to allow current to flow through the resistor.
`2`: Second pin of the resistor. It connects to another point in the circuit, completing the path for current to flow through the resistor.
Attributes:
value: Specifies the resistance in ohms (Ω). The value is "1000" (1 kΩ).""",
    "74hc595": """type: 74hc595
pins: 
`DS`: Receives serial data to be shifted into the register.
`SHCP`: Clock signal to shift data into the register on each rising edge.
`STCP`: Latches the shifted data to the output pins on a rising edge.
`OE`: Enables the outputs when low. Connect to GND if not used.
`Q0` to `Q7`: 8-bit parallel output pins for driving external devices.
`MR`: Clears the shift register when low. Connect to VCC if not used.
`GND`: Ground pin for connecting to the circuit's ground.
`VCC`: Supply voltage pin (typically 5V) for powering the chip.""",
    "servo": """type: servo
pins: 
`PWM`: Servo control signal.
`V+`: Positive voltage (5V).
`GND`: Ground.""",
}

PLATFORM_INFO = """type: arduino-mega
pins:
`0` to `53`: Digital GPIO pins for input/output operations.
`A0` to `A15`: Analog input pins (can also be used as digital GPIO pins).
`GND.1` to `GND.5`: Ground pins for connecting to the circuit's ground.
`VIN`: Input voltage pin for external power supply (7-12V recommended).
`5V`: Output pin providing 5V power to connected components.
Digital pins `2` … `13`, `44`, `45`, and `46` have hardware PWM support (total of 15 PWM channels).
"""

SYSTEM_PROMPT = "You are an expert in embeded system design."

CONNECTION_NOTE = (
    'Each line in the list represents a single connection between two components, '
    'where the elements are formatted as "id:pin ". For example, '
    '["uno:GND.1", "led1:COM"] indicates a connection between the GND.1 pin of the '
    '"uno" component and the COM pin of the "led1" component.'
)

TASK_NOTE = """### Task
Your task is to write an Arduino code to solve the problem described above. The code should be able to work with the hardware components listed in the "Components Usage" section, and the connections listed in the "Connections" section.
Note:
1. Your code should include void setup() and void loop() functions.
2. Your code should in code block : ```arduino ```
3. The package you can use is "Servo.h"
"""


@dataclass(frozen=True)
class Part:
    id: str
    type: str

    @property
    def kind(self) -> str:
        return self.type.removeprefix("wokwi-")

    @property
    def name(self) -> str:
        return NAMES.get(self.kind, self.kind)


@dataclass(frozen=True)
class Wire:
    a: str
    b: str

    @staticmethod
    def split(endpoint: str) -> tuple[str, str]:
        part, _, pin = endpoint.partition(":")
        return part, pin

    def other(self, part_id: str) -> str | None:
        for near, far in ((self.a, self.b), (self.b, self.a)):
            if self.split(near)[0] == part_id:
                return far
        return None

    def pin_on(self, part_id: str) -> str | None:
        for endpoint in (self.a, self.b):
            part, pin = self.split(endpoint)
            if part == part_id:
                return pin
        return None


@dataclass(frozen=True)
class Case:
    id: int
    problem: str
    parts: tuple[Part, ...]
    wires: tuple[Wire, ...]
    reference_sketch: str
    # The published tests, as prose. Not gradeable; see expected.py.
    prose_tests: tuple[str, ...] = field(default_factory=tuple)

    @property
    def board(self) -> str:
        return next(part.id for part in self.parts if part.type == BOARD_TYPE)

    @property
    def components(self) -> tuple[Part, ...]:
        return tuple(part for part in self.parts if part.type != BOARD_TYPE)

    def part(self, part_id: str) -> Part:
        return next(part for part in self.parts if part.id == part_id)

    def counts(self) -> dict[str, int]:
        tally: dict[str, int] = {}
        for part in self.components:
            tally[part.kind] = tally.get(part.kind, 0) + 1
        return tally

    def level(self) -> int:
        """Complexity level: distinct primary component types, 1 to 3.

        Resistors and shift registers accompany other parts rather than being
        sampled types, so they do not count.
        """
        return len(set(self.counts()) - {"resistor", "74hc595"})

    def hardware_vector(self) -> list[int]:
        tally = self.counts()
        return [tally.get(kind, 0) for kind in COMPONENT_ORDER]

    def usage(self) -> list[dict[str, str]]:
        return [{"type": part.kind, "id": part.id} for part in self.parts]

    def summary(self) -> str:
        return ", ".join(
            f"{kind}×{count}" if count > 1 else kind
            for kind, count in self.counts().items()
        )


def _decode(raw: str):
    try:
        decoded = json.loads(raw)
    except json.JSONDecodeError:
        return ast.literal_eval(raw)
    return ast.literal_eval(decoded) if isinstance(decoded, str) else decoded


@lru_cache(maxsize=2)
def load_cases(path: Path = None) -> tuple[Case, ...]:
    from config import DATASET

    records = json.loads(Path(path or DATASET).read_text(encoding="utf-8"))
    cases = []
    for record in records:
        diagram = _decode(record["diagram"])[PLATFORM]
        cases.append(
            Case(
                id=int(record["id"]),
                problem=record["problem"],
                parts=tuple(Part(id=p["id"], type=p["type"]) for p in diagram["parts"]),
                # Rows are triples; the third element is a wire colour.
                wires=tuple(Wire(a=row[0], b=row[1]) for row in diagram["connections"]),
                reference_sketch=record.get("sketch", ""),
                prose_tests=tuple(record.get("test") or ()),
            )
        )
    return tuple(cases)


def load_case(case_id: int) -> Case:
    for case in load_cases():
        if case.id == case_id:
            return case
    raise KeyError(f"case {case_id} is not in the dataset")


def build_prompt(case: Case, wires: tuple[Wire, ...]) -> str:
    """Compose the Setting 1 user turn.

    Wires are passed in rather than read off the case so the fixture can substitute
    its own pin assignment.
    """
    text = "\n".join([
        "### Problem Description",
        case.problem,
        "### Components Usage",
        str(case.usage()),
        "Note:",
        "**id**: the id of the component, which also mentioned in Problem Description",
        "**type**: the type of the component, which also mentioned in Components Infomration",
        "### Components Infomration",
        PLATFORM_INFO,
    ]) + "\n"

    for kind, count in zip(COMPONENT_ORDER, case.hardware_vector()):
        if count:
            text += f"---\n{COMPONENT_INFO[kind]}\n"

    text += "### Connections\n"
    text += "".join(f"{[wire.a, wire.b]}\n" for wire in wires)
    text += "\nNote:\n" + CONNECTION_NOTE + "\n"
    text += TASK_NOTE
    return text.replace("uno", "mega")


def initial_messages(case: Case, wires: tuple[Wire, ...]) -> list[dict[str, str]]:
    return [
        {"role": "system", "content": SYSTEM_PROMPT},
        {"role": "user", "content": build_prompt(case, wires)},
    ]
