"""Shared types and small helpers."""

import json
from dataclasses import asdict, dataclass, field, is_dataclass
from datetime import datetime
from enum import Enum
from pathlib import Path


def now() -> str:
    return datetime.now().strftime("%Y-%m-%d %H:%M:%S")


def stamp() -> str:
    return datetime.now().strftime("%Y%m%d-%H%M%S")


def plain(value):
    """Make dataclasses, enums and paths JSON-serialisable."""
    if is_dataclass(value) and not isinstance(value, type):
        return {key: plain(item) for key, item in asdict(value).items()}
    if isinstance(value, Enum):
        return value.value
    if isinstance(value, Path):
        return str(value)
    if isinstance(value, dict):
        return {str(key): plain(item) for key, item in value.items()}
    if isinstance(value, (list, tuple)):
        return [plain(item) for item in value]
    return value


def write_json(path: Path, payload) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_suffix(path.suffix + ".tmp")
    temporary.write_text(json.dumps(plain(payload), indent=2), encoding="utf-8")
    # The UI polls these files, so a half-written one must never be readable.
    temporary.replace(path)


def read_json(path: Path, default=None):
    if not Path(path).exists():
        return default
    try:
        return json.loads(Path(path).read_text(encoding="utf-8"))
    except json.JSONDecodeError:
        return default


def append_jsonl(path: Path, payload) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("a", encoding="utf-8") as handle:
        handle.write(json.dumps(plain(payload)) + "\n")


def read_jsonl(path: Path) -> list[dict]:
    if not Path(path).exists():
        return []
    rows = []
    for line in Path(path).read_text(encoding="utf-8").splitlines():
        if line.strip():
            rows.append(json.loads(line))
    return rows


@dataclass
class Interval:
    """A span during which one pin held one value."""

    start_s: float
    end_s: float
    value: float

    def describe(self, as_level: bool = True) -> str:
        shown = ("high" if self.value else "low") if as_level else f"{self.value:.0f}"
        return f"{shown} {self.start_s:.2f}-{self.end_s:.2f}s"


@dataclass
class PinTrace:
    """What one sampler pin saw for the whole run."""

    pin: str
    role: str
    part_id: str
    label: str = ""
    # Level changes as (seconds, level).
    edges: list[tuple[float, int]] = field(default_factory=list)
    # Duty or pulse measurements as (seconds, value).
    samples: list[tuple[float, float]] = field(default_factory=list)
    # Set when the firmware stopped emitting individual edges and counted instead.
    overflow_count: int = 0
    min_interval_us: int = 0
    # Handler entries during the run. Far above the edge count means the pin was
    # switching faster than it could be followed.
    interrupt_entries: int = 0

    def value_at(self, seconds: float) -> float | None:
        """The most recent value at or before a moment.

        The series is sorted rather than walked in arrival order, so one stray
        timestamp cannot cut the search short and make every later lookup empty.
        """
        latest = None
        for time_s, value in sorted(self.edges) + sorted(self.samples):
            if time_s <= seconds:
                latest = float(value)
        return latest

    def intervals(self, until_s: float = None) -> list[Interval]:
        """Spans of constant value.

        The last span runs to the end of the observation window rather than to its
        own start, which would otherwise render as a zero-length "0.00-0.00s".
        """
        series = sorted(self.edges) if self.edges else sorted(self.samples)
        if not series:
            return []
        spans = []
        for index, (time_s, value) in enumerate(series):
            if index + 1 < len(series):
                end = series[index + 1][0]
            else:
                end = max(time_s, until_s) if until_s is not None else time_s
            spans.append(Interval(start_s=time_s, end_s=end, value=float(value)))
        return spans


@dataclass
class Trace:
    """Everything the sampler reported for one run."""

    case_id: int
    duration_s: float
    pins: dict[str, PinTrace] = field(default_factory=dict)
    presses: list[tuple[float, str]] = field(default_factory=list)
    # False when no reset line was wired, which makes absolute timestamps
    # meaningless because sampling then starts at GO rather than at the device's boot.
    timed_from_reset: bool = True
    notes: str = ""

    def for_part(self, part_id: str) -> list[PinTrace]:
        rows = [pin for pin in self.pins.values() if pin.part_id == part_id]
        return sorted(rows, key=lambda pin: pin.label)

    def press_time(self, index: int) -> float | None:
        return self.presses[index][0] if 0 <= index < len(self.presses) else None

    @property
    def silent(self) -> bool:
        return all(not pin.edges and not pin.samples for pin in self.pins.values())


@dataclass
class CameraEvent:
    """A moment at which enough pixels changed to count as something happening."""

    time_s: float
    brightened: int
    darkened: int
    frame_path: str = ""


@dataclass
class CameraReport:
    available: bool = False
    description: str = ""
    events: list[CameraEvent] = field(default_factory=list)
    montage_path: str = ""
    seconds: float = 0.0
    prompt_tokens: int = 0
    reply_tokens: int = 0
    note: str = ""

    @staticmethod
    def unavailable(reason: str) -> "CameraReport":
        return CameraReport(available=False, note=reason)


@dataclass
class RunState:
    """Progress of the run in flight, polled by the run page.

    Lives here rather than in app.py so scripts and checks can use it without the
    web framework installed.
    """

    busy: bool = False
    case_id: int | None = None
    model: str = ""
    lines: list[str] = field(default_factory=list)
    done: bool = False
    error: str = ""
    cancelling: bool = False
    outcomes: list[dict] = field(default_factory=list)

    def say(self, message: str) -> None:
        self.lines.append(message)
        del self.lines[:-200]

    def start(self, case_id: int, model: str) -> None:
        self.busy, self.done, self.error = True, False, ""
        self.cancelling = False
        self.case_id, self.model = case_id, model
        self.lines, self.outcomes = [], []

    def request_cancel(self) -> None:
        if self.busy:
            self.cancelling = True
            self.say("cancelling, finishing the step in progress")

    def finish(self, error: str = "") -> None:
        if error:
            self.error = error
            self.say(error)
        self.busy, self.done, self.cancelling = False, True, False

    def snapshot(self) -> dict:
        return {
            "busy": self.busy, "done": self.done, "case_id": self.case_id,
            "model": self.model, "lines": self.lines[-60:],
            "error": self.error, "cancelling": self.cancelling,
            "outcomes": self.outcomes,
        }
