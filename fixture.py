"""Pin assignment, the sampler probe plan, and the wiring checklist."""

from dataclasses import dataclass

from config import SAMPLER_FQBN, SAMPLER_PINS
from embedbench import POWER_PINS, Case, Wire

# Board pins each component slot occupies under the disjoint map. Servos and
# brightness-controlled LEDs need PWM, which on a Mega is 2-13 and 44-46.
SLOTS = {
    "led:1": ["2"], "led:2": ["3"], "led:3": ["4"],
    "rgb-led:1": ["5", "6", "7"], "rgb-led:2": ["8", "9", "10"],
    "rgb-led:3": ["11", "12", "13"],
    "servo:1": ["44"], "servo:2": ["45"], "servo:3": ["46"],
    "74hc595:1": ["22", "23", "24"], "74hc595:2": ["25", "26", "27"],
    "led-bar-graph:1": ["30", "31", "32", "33", "34", "35", "36", "37", "38", "39"],
    "pushbutton:1": ["40"], "pushbutton:2": ["41"], "pushbutton:3": ["42"],
    "slide-potentiometer:1": ["A0"], "slide-potentiometer:2": ["A1"],
    "slide-potentiometer:3": ["A2"],
    # Driven entirely through a shift register, so no board pins of its own.
    "7segment:1": [], "7segment:2": [], "7segment:3": [],
}

SEGMENTS = ["A", "B", "C", "D", "E", "F", "G"]
PIN_ORDER = {"74hc595": ["DS", "SHCP", "STCP"], "rgb-led": ["R", "G", "B"]}

# Roles the sampler can give a pin. READ and PULSE are inputs to us; PRESS,
# ANALOG and RESET are outputs we drive.
READ, DUTY, PULSE, PRESS, ANALOG, RESET = "READ", "DUTY", "PULSE", "PRESS", "ANALOG", "RESET"
DRIVEN = {PRESS, ANALOG, RESET}

# Which sampler role a component needs, taken from how its expected states check it.
# A pin driven with analogWrite switches at about 490 Hz, so watching it for edges
# would raise interrupts forever; those are timed with pulseIn instead.
ROLE_FOR_CHECK = {
    "level": READ, "bars": READ, "digit": READ,
    "duty": DUTY, "rgb": DUTY, "angle": PULSE,
}


@dataclass(frozen=True)
class Assignment:
    part_id: str
    kind: str
    component_pin: str
    board_pin: str
    original_pin: str

    @property
    def moved(self) -> bool:
        return self.board_pin != self.original_pin


@dataclass(frozen=True)
class Probe:
    sampler_pin: str
    role: str
    part_id: str
    # The physical point to clip onto, as "part:pin".
    node: str
    channel: int = 0
    label: str = ""

    @property
    def driven(self) -> bool:
        return self.role in DRIVEN

    @property
    def signal(self) -> str:
        return f"D{self.sampler_pin}" if self.sampler_pin.isdigit() else self.sampler_pin


@dataclass(frozen=True)
class Plan:
    case_id: int
    mode: str
    assignments: tuple[Assignment, ...]
    wires: tuple[Wire, ...]
    probes: tuple[Probe, ...]

    def for_part(self, part_id: str) -> tuple[Probe, ...]:
        rows = [probe for probe in self.probes if probe.part_id == part_id]
        return tuple(sorted(rows, key=lambda probe: probe.channel))

    def observed(self) -> tuple[Probe, ...]:
        return tuple(probe for probe in self.probes if not probe.driven)

    def inputs(self) -> tuple[Probe, ...]:
        """Lines driven to exercise the task, excluding the reset control line."""
        return tuple(probe for probe in self.probes if probe.role in (PRESS, ANALOG))

    def reset_probe(self) -> Probe | None:
        return next((p for p in self.probes if p.role == RESET), None)

    def config_line(self) -> str:
        return "CONFIG " + ",".join(f"{p.signal}={p.role}" for p in self.probes)


class PinPool:
    def __init__(self, fqbn: str = None) -> None:
        table = SAMPLER_PINS[fqbn or SAMPLER_FQBN]
        self.pools = {
            READ: list(table["read"]),
            DUTY: list(table["duty"]),
            PULSE: list(table["pulse"]),
            PRESS: list(table["press"]),
            ANALOG: list(table["analog_out"]),
            RESET: [table["reset"]],
        }

    def take(self, role: str) -> str:
        if not self.pools[role]:
            raise ValueError(
                f"the sampler has no {role} pins left. "
                f"A Mega sampler has more; set SAMPLER_FQBN in config.py."
            )
        return self.pools[role].pop(0)


def _slots(case: Case) -> dict[str, str]:
    seen: dict[str, int] = {}
    mapping: dict[str, str] = {}
    for part in case.components:
        if part.kind == "resistor":
            continue
        index = seen.get(part.kind, 0) + 1
        seen[part.kind] = index
        mapping[part.id] = f"{part.kind}:{index}"
    return mapping


def slot_of(case: Case, part_id: str) -> str | None:
    return _slots(case).get(part_id)


def _board_links(case: Case) -> list[tuple[Wire, str, str]]:
    """Wires from the board to a component on a signal pin, as (wire, far end, board pin)."""
    rows = []
    for wire in case.wires:
        board_pin = wire.pin_on(case.board)
        if board_pin is None or board_pin in POWER_PINS:
            continue
        far = wire.other(case.board)
        if far is not None:
            rows.append((wire, far, board_pin))
    return rows


def _ordered(kind: str, pins: list[str]) -> list[str]:
    if kind in PIN_ORDER:
        known = [pin for pin in PIN_ORDER[kind] if pin in pins]
        return known + sorted(pin for pin in pins if pin not in known)
    if kind == "led-bar-graph":
        return sorted(pins, key=lambda pin: int(pin[1:]) if pin[1:].isdigit() else 0)
    return sorted(pins)


def _assign_pins(case: Case, mode: str) -> tuple[list[Assignment], dict[Wire, Wire]]:
    slots = _slots(case)
    grouped: dict[str, list[tuple[Wire, str, str]]] = {}
    for wire, far, board_pin in _board_links(case):
        grouped.setdefault(Wire.split(far)[0], []).append((wire, far, board_pin))

    assignments: list[Assignment] = []
    rewritten: dict[Wire, Wire] = {}

    for part_id, rows in grouped.items():
        kind = case.part(part_id).kind
        component_pins = [Wire.split(far)[1] for _, far, _ in rows]
        slot = slots.get(part_id)

        if mode == "keep" or slot is None:
            target = {pin: board for pin, (_, _, board) in zip(component_pins, rows)}
        else:
            available = SLOTS[slot]
            ordered = _ordered(kind, component_pins)
            if len(ordered) > len(available):
                raise ValueError(
                    f"case {case.id}: {part_id} needs {len(ordered)} pins, "
                    f"slot {slot} has {len(available)}"
                )
            target = dict(zip(ordered, available))

        for wire, far, original in rows:
            component_pin = Wire.split(far)[1]
            board_pin = target.get(component_pin, original)
            assignments.append(
                Assignment(part_id, kind, component_pin, board_pin, original)
            )
            if board_pin != original:
                endpoint = f"{case.board}:{board_pin}"
                rewritten[wire] = (
                    Wire(endpoint, wire.b)
                    if Wire.split(wire.a)[0] == case.board
                    else Wire(wire.a, endpoint)
                )
    return assignments, rewritten


def _register_for(case: Case, display_id: str) -> str | None:
    for wire in case.wires:
        far = wire.other(display_id)
        if far is None:
            continue
        part_id = Wire.split(far)[0]
        if part_id != display_id and case.part(part_id).kind == "74hc595":
            return part_id
    return None


def _segment_outputs(case: Case, display_id: str, register_id: str) -> dict[str, str]:
    mapping = {}
    for wire in case.wires:
        for near, far in ((wire.a, wire.b), (wire.b, wire.a)):
            near_part, near_pin = Wire.split(near)
            far_part, far_pin = Wire.split(far)
            if near_part == register_id and far_part == display_id and near_pin.startswith("Q"):
                mapping[far_pin] = near_pin
    return mapping


def _roles_from_expected(case_id: int) -> dict[str, str]:
    """How each component is checked, which decides how it must be watched."""
    import expected

    entry = expected.for_case(case_id)
    if entry is None:
        return {}
    roles: dict[str, str] = {}
    all_checks = entry.get("checks", [])
    if not all_checks:
        for scenario in entry.get("scenarios", []):
            all_checks.extend(scenario.get("checks", []))
    for check in all_checks:
        for part_id, spec in check.get("expect", {}).items():
            role = ROLE_FOR_CHECK.get(spec[0])
            if role:
                roles[part_id] = role
    return roles


def build_plan(case: Case, mode: str = "disjoint") -> Plan:
    if mode not in ("disjoint", "keep"):
        raise ValueError(f"unknown pin mode {mode!r}")
    wanted = _roles_from_expected(case.id)

    assignments, rewritten = _assign_pins(case, mode)
    wires = tuple(rewritten.get(wire, wire) for wire in case.wires)
    by_part: dict[str, list[Assignment]] = {}
    for item in assignments:
        by_part.setdefault(item.part_id, []).append(item)

    pool = PinPool()
    probes: list[Probe] = [
        Probe(pool.take(RESET), RESET, case.board, f"{case.board}:RESET", 0, "reset line")
    ]

    for part in case.components:
        kind = part.kind
        if kind in ("resistor", "74hc595"):
            # A register's own board pins carry clock and data, which nothing needs
            # to check; its outputs are covered by the display below.
            continue

        if kind == "7segment":
            register = _register_for(case, part.id)
            if register is None:
                raise ValueError(f"case {case.id}: {part.id} has no shift register")
            outputs = _segment_outputs(case, part.id, register)
            for channel, segment in enumerate(SEGMENTS):
                output = outputs.get(segment)
                if output:
                    probes.append(Probe(
                        pool.take(READ), READ, part.id,
                        f"{register}:{output}", channel, f"segment {segment}",
                    ))
            continue

        rows = by_part.get(part.id, [])
        if not rows:
            continue

        if kind == "servo":
            for channel, row in enumerate(rows):
                probes.append(Probe(
                    pool.take(PULSE), PULSE, part.id,
                    f"{case.board}:{row.board_pin}", channel, "control pulse",
                ))
        elif kind == "pushbutton":
            probes.append(Probe(
                pool.take(PRESS), PRESS, part.id,
                f"{case.board}:{rows[0].board_pin}", 0, "press line",
            ))
        elif kind == "slide-potentiometer":
            probes.append(Probe(
                pool.take(ANALOG), ANALOG, part.id,
                f"{case.board}:{rows[0].board_pin}", 0, "wiper",
            ))
        else:
            # Default to edges; a component checked by brightness or colour is
            # timed instead.
            role = wanted.get(part.id, DUTY if kind == "rgb-led" else READ)
            if role not in (READ, DUTY):
                role = READ
            for channel, row in enumerate(rows):
                probes.append(Probe(
                    pool.take(role), role, part.id,
                    f"{case.board}:{row.board_pin}", channel, row.component_pin,
                ))

    return Plan(
        case_id=case.id,
        mode=mode,
        assignments=tuple(sorted(assignments, key=lambda a: (a.kind, a.part_id, a.component_pin))),
        wires=wires,
        probes=tuple(probes),
    )


def wiring_steps(case: Case, plan: Plan) -> list[dict]:
    """A checklist for building the circuit, grouped by component."""
    grouped: dict[str, list[dict]] = {}
    for wire in plan.wires:
        part_a, pin_a = Wire.split(wire.a)
        part_b, pin_b = Wire.split(wire.b)
        subject = part_b if part_a == case.board else part_a
        try:
            label = f"{case.part(subject).name} ({subject})"
        except StopIteration:
            label = subject
        power = pin_a in POWER_PINS or pin_b in POWER_PINS
        grouped.setdefault(subject, []).append({
            "component": label,
            "a": tidy(wire.a),
            "b": tidy(wire.b),
            # Only the component side: a board pin called A2 is an analog input,
            # not the second anode of anything.
            "explain": explain_pin(wire.b if part_a == case.board else wire.a),
            "note": "power" if power else "",
        })

    steps = []
    for part in case.parts:
        steps.extend(grouped.pop(part.id, []))
    for leftover in grouped.values():
        steps.extend(leftover)
    return steps


# What a person needs to know to build each component correctly, beyond the
# netlist. Keyed by component type, so a case shows only the notes that apply to it
# and a new case needs no extra authoring.
# What each component pin name means, for the wiring list.
PIN_MEANING = {
    "A": "anode, the positive leg",
    "C": "cathode, the negative leg",
    "COM": "common, to ground",
    "SIG": "wiper output",
    "VCC": "supply, to 5V",
    "GND": "ground",
    "PWM": "control signal",
    "V+": "supply, to 5V",
    "DS": "serial data in",
    "SHCP": "shift clock",
    "STCP": "latch clock",
    "OE": "output enable, to ground",
    "MR": "master reset, to 5V",
    "DP": "decimal point",
}
for _segment in "ABCDEFG":
    PIN_MEANING.setdefault(_segment, f"segment {_segment}")
for _index in range(1, 11):
    PIN_MEANING[f"A{_index}"] = f"anode of LED {_index}"
    PIN_MEANING[f"C{_index}"] = f"cathode of LED {_index}"
for _index in range(8):
    PIN_MEANING[f"Q{_index}"] = f"parallel output {_index}"


def explain_pin(endpoint: str) -> str:
    """What the pin half of an "id:pin" endpoint means, or an empty string."""
    _, _, pin = endpoint.partition(":")
    base = pin.split(".")[0]
    return PIN_MEANING.get(pin) or PIN_MEANING.get(base, "")


def tidy(endpoint: str) -> str:
    """Drop the index from numbered ground and supply pins; they are all one net."""
    part, _, pin = endpoint.partition(":")
    if pin.split(".")[0] in ("GND", "5V", "3V3", "VIN"):
        return f"{part}:{pin.split('.')[0]}"
    return endpoint


BUILD_NOTES = {
    "slide-potentiometer": [
        "10k resistor from the sampler pin to the board's analog pin, 10uF from "
        "that analog pin to ground",
        "Leave the potentiometer's outer legs disconnected",
    ],
    "servo": [
        "A servo can reset the board when it stalls; if a run stops early, that is why",
    ],
    "led": [
        "Series resistor on every LED, 220 ohm",
    ],
    "7segment": [
        "The sampler clips onto the shift register's Q outputs, not the display",
    ],
    "pushbutton": [
        "Never pressed by hand; the sampler drives the line",
    ],
}


def build_notes(case: Case) -> list[dict]:
    """Component-specific notes for the case being wired."""
    kinds = {part.kind for part in case.components}
    return [
        {"component": kind, "text": text}
        for kind in sorted(kinds)
        for text in BUILD_NOTES.get(kind, [])
    ]
