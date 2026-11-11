"""arduino-cli and the sampler serial protocol."""

import json
import re
import shutil
import subprocess
import time
from dataclasses import dataclass, field
from pathlib import Path

import config
from common import PinTrace, Trace
from fixture import PRESS, PULSE, READ, RESET, Plan

CODE_FENCE = re.compile(r"```(?:arduino|cpp|c\+\+|c)?\s*\n(.*?)```", re.DOTALL | re.I)
GCC_ERROR = re.compile(r"^(.*?):(\d+):(\d+):\s*(error|warning):\s*(.*)$")


class BoardError(RuntimeError):
    pass


@dataclass
class BuildResult:
    ok: bool
    errors: list[str] = field(default_factory=list)
    raw: str = ""
    build_dir: Path | None = None
    seconds: float = 0.0

    def report(self, limit: int = None) -> str:
        """Compiler output trimmed for the prompt.

        Raw AVR-GCC output is mostly include traces; a small model spends its
        context on them and misses the error.
        """
        limit = limit or config.MAX_COMPILER_ERRORS
        if not self.errors:
            tail = self.raw.strip().splitlines()[-6:]
            return "\n".join(tail) or "The build failed without a specific message."
        shown = self.errors[:limit]
        if len(self.errors) > limit:
            shown.append(f"({len(self.errors) - limit} further error(s) not shown)")
        return "\n".join(shown)


@dataclass(frozen=True)
class AttachedBoard:
    port: str
    serial_number: str
    fqbn: str
    name: str


def cli_available() -> bool:
    return shutil.which("arduino-cli") is not None


def _run(args: list[str], timeout: float = 180.0) -> subprocess.CompletedProcess:
    if not cli_available():
        raise BoardError(
            "arduino-cli is not on PATH. Install it with `brew install arduino-cli`, "
            "then `arduino-cli core install arduino:avr`."
        )
    try:
        return subprocess.run(["arduino-cli", *args], capture_output=True, text=True, timeout=timeout)
    except subprocess.TimeoutExpired as error:
        raise BoardError(f"arduino-cli timed out: {' '.join(args)}") from error


def list_boards() -> list[AttachedBoard]:
    result = _run(["board", "list", "--format", "json"], timeout=60)
    try:
        payload = json.loads(result.stdout or "{}")
    except json.JSONDecodeError:
        return []
    entries = payload.get("detected_ports", payload) if isinstance(payload, dict) else payload

    boards = []
    for entry in entries or []:
        port = entry.get("port", {})
        matching = entry.get("matching_boards") or entry.get("boards") or []
        first = matching[0] if matching else {}
        boards.append(AttachedBoard(
            port=port.get("address", ""),
            serial_number=(port.get("properties") or {}).get("serialNumber", ""),
            fqbn=first.get("fqbn", ""),
            name=first.get("name", port.get("label", "")),
        ))
    return boards


def resolve_ports() -> tuple[str, str]:
    """Find both boards by USB serial number.

    Never by enumeration order: with two boards on a hub a replug swaps the port
    names, and the model's sketch would land on the sampler.
    """
    attached = list_boards()
    by_serial = {board.serial_number: board.port for board in attached if board.serial_number}

    device = by_serial.get(config.DEVICE_SERIAL, "")
    sampler = by_serial.get(config.SAMPLER_SERIAL, "")

    missing = [name for name, port in (("device", device), ("sampler", sampler)) if not port]
    if missing:
        listing = "\n".join(
            f"  {b.port}  {b.name or b.fqbn or 'unknown'}  serial={b.serial_number or '-'}"
            for b in attached
        ) or "  (nothing attached)"
        raise BoardError(
            f"could not resolve the {' and '.join(missing)} board. Attached:\n{listing}\n"
            "Copy the serial numbers into DEVICE_SERIAL and SAMPLER_SERIAL in config.py."
        )
    if device == sampler:
        raise BoardError(f"both roles resolved to {device}; they must be different boards")
    return device, sampler


def extract_sketch(response: str) -> str:
    """Pull Arduino source out of a model reply."""
    body = response.split("</think>")[-1]
    fenced = CODE_FENCE.findall(body)
    if fenced:
        # The last fence is the final revision when a model shows its working.
        return fenced[-1].strip()
    if "void setup" in body and "void loop" in body:
        return body.strip()
    raise BoardError("no Arduino code block in the response")


def write_sketch(name: str, code: str) -> Path:
    """Write code into a folder named after its .ino, as arduino-cli requires."""
    directory = config.WORKSPACE / name
    directory.mkdir(parents=True, exist_ok=True)
    (directory / f"{name}.ino").write_text(code.rstrip() + "\n", encoding="utf-8")
    return directory


def compile_sketch(sketch_dir: Path, fqbn: str = None) -> BuildResult:
    fqbn = fqbn or config.DEVICE_FQBN
    build_dir = sketch_dir.parent / f"{sketch_dir.name}_build"
    started = time.monotonic()
    result = _run([
        "compile", "--fqbn", fqbn, "--format", "json",
        "--build-path", str(build_dir), str(sketch_dir),
    ])
    elapsed = time.monotonic() - started
    raw = (result.stdout or "") + "\n" + (result.stderr or "")

    errors = []
    try:
        payload = json.loads(result.stdout or "{}")
        builder = payload.get("builder_result", payload)
        for item in builder.get("diagnostics") or []:
            where = Path(item.get("file", "")).name or "sketch"
            errors.append(
                f"{where}:{item.get('line', 0)}:{item.get('column', 0)}: "
                f"{item.get('severity', 'error')}: {item.get('message', '').strip()}"
            )
    except json.JSONDecodeError:
        pass

    if not errors:
        for line in raw.splitlines():
            match = GCC_ERROR.match(line.strip())
            if match:
                errors.append(
                    f"{Path(match.group(1)).name}:{match.group(2)}:{match.group(3)}: "
                    f"{match.group(4)}: {match.group(5)}"
                )

    return BuildResult(
        ok=result.returncode == 0,
        errors=[e for e in errors if ": error:" in e] or errors,
        raw=raw.strip(),
        build_dir=build_dir,
        seconds=elapsed,
    )


def upload_sketch(sketch_dir: Path, port: str, fqbn: str = None,
                  build_dir: Path = None) -> tuple[bool, str]:
    """Upload a compiled sketch. Returns whether it worked and what avrdude said.

    Reusing an existing build directory is much faster, but some arduino-cli
    versions reject --input-dir alongside a sketch path, so a failure there falls
    back to compiling and uploading in one command.
    """
    fqbn = fqbn or config.DEVICE_FQBN

    if build_dir:
        result = _run([
            "upload", "--fqbn", fqbn, "--port", port,
            "--input-dir", str(build_dir), str(sketch_dir),
        ], timeout=180)
        if result.returncode == 0:
            return True, "uploaded"
        first_error = ((result.stdout or "") + (result.stderr or "")).strip()
    else:
        first_error = ""

    result = _run([
        "compile", "--fqbn", fqbn, "--upload", "--port", port, str(sketch_dir),
    ], timeout=240)
    output = ((result.stdout or "") + "\n" + (result.stderr or "")).strip()
    if result.returncode == 0:
        return True, "uploaded"
    return False, _upload_hint(port, (first_error + "\n" + output).strip())


def _upload_hint(port: str, output: str) -> str:
    """Add the likely cause, since avrdude's own messages are opaque."""
    lowered = output.lower()
    hints = []
    if "permission" in lowered or "resource busy" in lowered:
        hints.append(
            f"Something else is holding {port}. Close any serial monitor, including "
            "the Arduino IDE, and unplug anything else on the hub."
        )
    if "not in sync" in lowered or "programmer is not responding" in lowered:
        hints.append(
            "The board did not answer the bootloader. On a clone Uno this usually "
            "means the CH340 driver is missing; on a genuine board, try a different "
            "USB cable, since charge-only cables carry no data."
        )
    if "no device found" in lowered or "can't open device" in lowered:
        hints.append(f"{port} disappeared. Replug the board and reload the Boards page.")
    if "programmer" in lowered and "avrdude" in lowered and not hints:
        hints.append(
            "Check the board really is the type set in config.py. An Uno flashed as "
            "a Mega, or the reverse, fails exactly like this."
        )
    tail = "\n".join(output.splitlines()[-25:])
    return ("\n\n".join(hints) + "\n\n" + tail).strip() if hints else tail


def firmware_version() -> str:
    """The banner string in the firmware source on disk.

    Reported before flashing, because arduino-cli will happily compile and upload a
    stale file and report success: "uploaded" says nothing about which version.
    """
    source = config.FIRMWARE / "sampler.ino"
    if not source.exists():
        return ""
    for line in source.read_text(encoding="utf-8").splitlines():
        if "READY sampler" in line:
            start = line.index("READY sampler")
            return line[start:].split('"')[0].strip()
    return ""


def flash_sampler(port: str) -> tuple[bool, str]:
    source = config.FIRMWARE / "sampler.ino"
    if not source.exists():
        return False, (
            f"no firmware at {source}. The folder name must match the sketch, so it "
            f"has to be {config.FIRMWARE.name}/sampler.ino exactly."
        )

    version = firmware_version()
    header = f"compiling {source} ({version or 'no banner found'})"

    build = compile_sketch(config.FIRMWARE, config.SAMPLER_FQBN)
    if not build.ok:
        return False, header + "\n\nit did not compile:\n\n" + build.report()

    # No build dir: the sampler is flashed once, so correctness beats speed here.
    ok, note = upload_sketch(config.FIRMWARE, port, config.SAMPLER_FQBN)
    if not ok:
        return False, header + "\n\n" + note
    return True, (
        f"{header}\nuploaded to {port}\n"
    )


def ping_sampler(port: str) -> tuple[bool, str]:
    """Check the sampler answers before anything depends on it.

    Catches a wrong baud rate or unflashed firmware in two seconds rather than as a
    mysterious timeout in the middle of a run.
    """
    try:
        with Sampler(port) as sampler:
            sampler._write("PING")
            reply = sampler._read()
            banner = sampler.banner
        if reply.startswith("OK PONG"):
            return True, (
                f"sampler answered on {port} at {config.SAMPLER_BAUD} baud\n"
            )
        return False, f"sampler said {reply!r} instead of OK PONG"
    except BoardError as error:
        return False, str(error)


class Sampler:
    """Serial client for the probe board.

    Speaks the line protocol and parses replies into a Trace. Knows nothing about
    grading.
    """

    def __init__(self, port: str) -> None:
        self.port = port
        self.banner = ""
        self._serial = None

    def __enter__(self) -> "Sampler":
        try:
            import serial
        except ImportError as error:
            raise BoardError("pyserial is needed; pip install pyserial") from error
        try:
            self._serial = serial.Serial(self.port, config.SAMPLER_BAUD, timeout=2.0)
        except Exception as error:
            raise BoardError(f"could not open sampler on {self.port}: {error}") from error

        # Opening the port pulls DTR and resets the board, and the operating system
        # may still be holding output from the previous session. Waiting for a
        # banner is not enough on its own: a stale one would let us start sending
        # while the board is still booting, and the real banner would then land in
        # the middle of the command sequence. So wait out the boot, throw away
        # everything buffered, and prove it is listening with a ping.
        time.sleep(config.SAMPLER_BOOT_WAIT_S)
        self._serial.reset_input_buffer()
        self._serial.reset_output_buffer()

        for _ in range(3):
            self._write("PING")
            deadline = time.monotonic() + 2.0
            while time.monotonic() < deadline:
                line = self._read()
                if not line:
                    continue
                if line.startswith("READY"):
                    self.banner = line
                    continue
                if line.startswith("OK PONG"):
                    return self
        raise BoardError(
            f"sampler on {self.port} did not answer a ping. Check that sampler.ino "
            f"is flashed and that the baud rate is {config.SAMPLER_BAUD}."
        )

    def __exit__(self, *_) -> None:
        if self._serial:
            self._serial.close()
            self._serial = None

    def _write(self, text: str) -> None:
        self._serial.write((text + "\n").encode("ascii"))
        self._serial.flush()

    def _read(self) -> str:
        return self._serial.readline().decode("ascii", errors="replace").strip()

    def _expect_ok(self, sent: str) -> None:
        """Wait for an acknowledgement, tolerating leftover chatter.

        A banner here means the board reset mid-conversation, which is worth saying
        plainly rather than reporting as a rejected command.
        """
        deadline = time.monotonic() + 3.0
        seen = []
        while time.monotonic() < deadline:
            reply = self._read()
            if not reply:
                continue
            if reply.startswith("OK"):
                return
            if reply.startswith("READY"):
                raise BoardError(
                    f"the sampler reset while {sent!r} was being sent. Something is "
                    "rebooting it mid-run: check that both boards share a ground and "
                    "that the device under test is not drawing enough current to "
                    "brown out the hub."
                )
            if reply.startswith("ERR"):
                raise BoardError(f"sampler rejected {sent!r}: {reply}")
            seen.append(reply)
        raise BoardError(
            f"sampler did not acknowledge {sent!r}"
            + (f"; it said {seen[-3:]} instead" if seen else " and said nothing")
        )

    def run(self, plan: Plan, entry: dict, on_start=None) -> Trace:
        """Configure, schedule inputs, reset the device and collect the trace.

        on_start fires the instant the device comes out of reset, which is how the
        camera gets the same window rather than a second pass with no inputs.
        """
        self._write("CLEAR")
        self._expect_ok("CLEAR")

        self._write(plan.config_line())
        self._expect_ok("CONFIG")

        by_part = {probe.part_id: probe for probe in plan.inputs()}
        for item in entry.get("inputs", []):
            part_id = item.get("press") or item.get("analog")
            probe = by_part.get(part_id)
            if probe is None:
                raise BoardError(f"no sampler pin drives {part_id!r}")
            at_ms = int(float(item["at"]) * 1000)
            if "press" in item:
                command = f"STIM {at_ms} {probe.signal} PRESS {int(item.get('hold_ms', 150))}"
            else:
                command = f"STIM {at_ms} {probe.signal} ANALOG {int(item.get('value', 0))}"
            self._write(command)
            self._expect_ok(command)

        duration_ms = int(float(entry["seconds"]) * 1000)
        self._write(f"ARM {duration_ms}")
        self._expect_ok("ARM")

        self._write("GO")
        return self._collect(plan, float(entry["seconds"]), on_start)

    def _collect(self, plan: Plan, seconds: float, on_start=None) -> Trace:
        trace = Trace(case_id=plan.case_id, duration_s=seconds)
        for probe in plan.probes:
            trace.pins[probe.sampler_pin] = PinTrace(
                pin=probe.sampler_pin, role=probe.role,
                part_id=probe.part_id, label=probe.label,
            )

        # GO pulses the reset line and only then starts the clock, so wait for
        # START: that instant is the device's own boot.
        deadline = time.monotonic() + config.OBSERVE_TIMEOUT_S
        while time.monotonic() < deadline:
            reply = self._read()
            if reply.startswith("START"):
                trace.timed_from_reset = reply.endswith("reset")
                if not trace.timed_from_reset:
                    trace.notes = (
                        "no reset line was wired, so timestamps start at GO rather "
                        "than at the device's boot"
                    )
                if on_start is not None:
                    on_start()
                break
            if reply.startswith("ERR"):
                raise BoardError(f"sampler said: {reply}")
        else:
            raise BoardError("sampler never reported START after GO")

        deadline = time.monotonic() + seconds + config.OBSERVE_TIMEOUT_S
        last_line, line_count, last_at = "", 0, time.monotonic()
        last_beat = -1
        while time.monotonic() < deadline:
            reply = self._read()
            if not reply:
                continue
            last_line, last_at = reply, time.monotonic()
            line_count += 1
            if reply.startswith("DONE"):
                return trace
            if reply.startswith("ERR"):
                raise BoardError(f"sampler said: {reply}")
            if reply.startswith("H "):
                last_beat = int(reply.split()[1])
                continue
            parse_line(reply, trace)

        # Knowing where the sampler got to, and what it last said, is the difference
        # between diagnosing this and guessing.
        quiet_for = time.monotonic() - last_at
        reached = f"reached {last_beat / 1000:.0f}s of {seconds:g}s" if last_beat >= 0 else (
            "never reported a heartbeat, so it stopped within the first second")
        trace.notes = (
            f"{trace.notes} the sampler stopped responding: {reached}, "
            f"{line_count} line(s) received, last was "
            f"{last_line or '(nothing after START)'!r}, silent for {quiet_for:.0f}s"
        ).strip()
        return trace


def _pin_of(signal: str) -> str:
    return signal[1:] if signal.startswith("D") and signal[1:].isdigit() else signal


def parse_line(reply: str, trace: Trace) -> None:
    """Parse one sampler line into the trace, ignoring anything unrecognised."""
    parts = reply.split()
    if not parts:
        return
    tag = parts[0]

    if tag == "T" and len(parts) >= 3:
        time_s = int(parts[1]) / 1_000_000
        signal, _, level = parts[2].partition("=")
        pin = trace.pins.get(_pin_of(signal))
        # An edge outside the window predates the clock and its microsecond count
        # has wrapped, so it describes nothing real.
        if pin and level and -0.001 <= time_s <= trace.duration_s + 1.0:
            pin.edges.append((time_s, int(level)))

    elif tag == "D" and len(parts) >= 4:
        time_s = int(parts[1]) / 1000
        pin = trace.pins.get(_pin_of(parts[2]))
        fields = dict(token.split("=", 1) for token in parts[3:] if "=" in token)
        if pin:
            pin.samples.append((time_s, float(fields.get("duty", 0))))

    elif tag == "P" and len(parts) >= 4:
        time_s = int(parts[1]) / 1000
        pin = trace.pins.get(_pin_of(parts[2]))
        fields = dict(token.split("=", 1) for token in parts[3:] if "=" in token)
        if pin:
            pin.samples.append((time_s, float(fields.get("pulse", 0))))

    elif tag == "E" and len(parts) >= 3:
        trace.presses.append((int(parts[1]) / 1000, " ".join(parts[2:])))

    elif tag == "S" and len(parts) >= 3:
        pin = trace.pins.get(_pin_of(parts[1]))
        fields = dict(token.split("=", 1) for token in parts[2:] if "=" in token)
        if pin:
            pin.overflow_count = int(fields.get("edges", 0))
            pin.min_interval_us = int(fields.get("min_interval_us", 0))
            pin.interrupt_entries = int(fields.get("entries", 0))
