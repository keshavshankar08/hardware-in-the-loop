"""Watching the circuit with a webcam.

Temporal contrast picks the moments something changed; the natural frames from
those moments are what the vision model sees. A difference image reads as grey mush
to a model trained on photographs, so the difference selects and the real frame
describes.

Three details decide whether this works at all.

Frames are scaled to a fixed width before differencing, and detection looks at the
most-changed 16x16 block rather than the whole frame. A total pixel count shrinks
as the camera moves back, so the same LED would read as half the signal from twice
the distance; one block stays saturated either way.

Frames are blurred first. Sensor grain is single-pixel noise, and a 50-level
threshold on a blurred frame clears it comfortably while a real change survives.

A frame is kept when motion stops, not when it starts. A servo sweeps for several
hundred milliseconds, so photographing the moment change begins catches the arm
mid-sweep and never records where it came to rest.
"""

import threading
import time
from pathlib import Path

import numpy as np

import config
from common import CameraEvent, CameraReport


class CameraError(RuntimeError):
    pass


def _cv2():
    try:
        import cv2
    except ImportError as error:
        raise CameraError(
            "opencv-python is needed for the camera; pip install opencv-python, "
            "or set CAMERA_ENABLED = False."
        ) from error
    return cv2


def temporal_contrast(previous: np.ndarray, current: np.ndarray,
                      threshold: int = None) -> np.ndarray:
    """Emulate a dynamic vision sensor: 255 brightened, 0 darkened, 127 unchanged."""
    threshold = config.TEMPORAL_CONTRAST_THRESHOLD if threshold is None else threshold
    frame = np.full(previous.shape, 127, dtype=np.uint8)
    difference = current.astype(np.float32) - previous.astype(np.float32)
    frame[difference > threshold] = 255
    frame[difference < -threshold] = 0
    return frame


def block_activity(contrast: np.ndarray, block: int = None) -> tuple[float, int, int]:
    """How saturated the busiest block is, with brightened and darkened pixel counts.

    The fraction returned is what the detector thresholds on, because it does not
    fall away as the camera moves back the way a whole-frame count would.
    """
    block = config.BLOCK_SIZE if block is None else block
    changed = (contrast != 127).astype(np.uint16)
    height, width = changed.shape
    rows, columns = height // block, width // block
    brightened = int((contrast == 255).sum())
    darkened = int((contrast == 0).sum())

    if rows == 0 or columns == 0:
        return float(changed.sum()) / changed.size, brightened, darkened

    trimmed = changed[: rows * block, : columns * block]
    per_block = trimmed.reshape(rows, block, columns, block).sum(axis=(1, 3))
    return float(per_block.max()) / (block * block), brightened, darkened


def prepare(frame, cv2) -> np.ndarray:
    """Grey, scale to a fixed width, and blur, so detection is distance and grain safe."""
    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    height, width = gray.shape
    if width != config.ANALYSIS_WIDTH:
        scale = config.ANALYSIS_WIDTH / width
        gray = cv2.resize(gray, (config.ANALYSIS_WIDTH, max(1, int(height * scale))))
    if config.BLUR_KERNEL >= 3:
        gray = cv2.GaussianBlur(gray, (config.BLUR_KERNEL, config.BLUR_KERNEL), 0)
    return gray


_camera_cache: list[dict] | None = None


class _QuietStderr:
    """Redirect the real stderr file descriptor for the duration of a block.

    The macOS capture backend prints "out device of bound" straight to stderr from
    C, so no OpenCV log level silences it. Probing an index past the last device is
    harmless and unavoidable, but it should not fill the terminal.
    """

    def __enter__(self):
        import os
        import sys

        sys.stderr.flush()
        self._saved = os.dup(2)
        self._null = os.open(os.devnull, os.O_WRONLY)
        os.dup2(self._null, 2)
        return self

    def __exit__(self, *_):
        import os
        import sys

        sys.stderr.flush()
        os.dup2(self._saved, 2)
        os.close(self._null)
        os.close(self._saved)


def list_cameras(limit: int = None, refresh: bool = False) -> list[dict]:
    """Which cameras are attached, so the interface can offer a choice.

    Cached for the life of the process: probing opens and closes every device, which
    is slow and noisy, and cameras do not come and go mid-session. Pass refresh=True
    after plugging one in.
    """
    global _camera_cache
    if _camera_cache is not None and not refresh:
        return _camera_cache

    cv2 = _cv2()
    limit = config.CAMERA_PROBE_LIMIT if limit is None else limit
    found, misses = [], 0

    with _QuietStderr():
        for index in range(limit):
            capture = cv2.VideoCapture(index)
            if capture.isOpened():
                found.append({
                    "index": index,
                    "width": int(capture.get(cv2.CAP_PROP_FRAME_WIDTH)),
                    "height": int(capture.get(cv2.CAP_PROP_FRAME_HEIGHT)),
                })
                misses = 0
            else:
                misses += 1
            capture.release()
            # Indices are contiguous on macOS, so two misses means the end.
            if misses >= 2:
                break

    _camera_cache = found
    return found


def open_camera():
    """Open the camera with exposure and white balance locked.

    This is the single thing most likely to break the camera path. Left automatic,
    an LED turning on makes the camera re-expose the whole scene: every pixel
    shifts, the detector fires everywhere, and differencing stops meaning anything.
    """
    cv2 = _cv2()
    capture = cv2.VideoCapture(config.CAMERA_INDEX)
    if not capture.isOpened():
        raise CameraError(f"could not open camera index {config.CAMERA_INDEX}")
    capture.set(cv2.CAP_PROP_FRAME_WIDTH, config.CAMERA_WIDTH)
    capture.set(cv2.CAP_PROP_FRAME_HEIGHT, config.CAMERA_HEIGHT)
    capture.set(cv2.CAP_PROP_FPS, config.CAMERA_FPS)
    capture.set(cv2.CAP_PROP_AUTO_EXPOSURE, 0.25)
    capture.set(cv2.CAP_PROP_EXPOSURE, config.CAMERA_EXPOSURE)
    capture.set(cv2.CAP_PROP_AUTO_WB, 0)
    # The first frames arrive while the sensor settles into manual mode.
    for _ in range(5):
        capture.read()
    return capture


def grab_still(output: Path) -> Path:
    cv2 = _cv2()
    capture = open_camera()
    try:
        ok, frame = capture.read()
        if not ok:
            raise CameraError("camera returned no frame")
        output.parent.mkdir(parents=True, exist_ok=True)
        cv2.imwrite(str(output), frame)
        return output
    finally:
        capture.release()


class Recorder:
    """Captures in a worker thread so it covers the same window as the probe.

    Both observations have to come from one run of the sketch. A second pass would
    start without a reset and without the sampler driving any inputs, so a circuit
    waiting for a button press would simply sit idle in front of the camera.
    """

    def __init__(self, seconds: float, output_dir: Path) -> None:
        self.seconds = seconds
        self.output_dir = Path(output_dir)
        self.events: list[CameraEvent] = []
        self.first_frame = None
        self.error = ""
        self.frames_seen = 0
        self._pending = (0, 0)
        self._thread: threading.Thread | None = None

    def start(self) -> None:
        self.output_dir.mkdir(parents=True, exist_ok=True)
        self._thread = threading.Thread(target=self._record, daemon=True)
        self._thread.start()

    def wait(self, timeout: float = None) -> None:
        if self._thread:
            self._thread.join(timeout if timeout is not None else self.seconds + 15)

    def _record(self) -> None:
        try:
            cv2 = _cv2()
            capture = open_camera()
        except CameraError as problem:
            self.error = str(problem)
            return

        previous = None
        moving = False
        quiet_since = None
        started = time.monotonic()

        try:
            while time.monotonic() - started <= self.seconds:
                ok, frame = capture.read()
                if not ok:
                    continue
                elapsed = time.monotonic() - started
                self.frames_seen += 1
                gray = prepare(frame, cv2)

                if previous is None:
                    self.first_frame = frame.copy()
                    previous = gray
                    continue

                contrast = temporal_contrast(previous, gray)
                busiest, brightened, darkened = block_activity(contrast)
                previous = gray

                if busiest >= config.BLOCK_CHANGE_FRACTION:
                    moving = True
                    quiet_since = None
                    self._pending = (brightened, darkened)
                    continue

                if not moving:
                    continue

                # Moving a moment ago and quiet since: the scene has settled, so this
                # frame shows where everything ended up rather than mid-transition.
                if quiet_since is None:
                    quiet_since = elapsed
                elif (elapsed - quiet_since) * 1000 >= config.SETTLE_MS:
                    path = self.output_dir / f"event_{len(self.events):02d}.jpg"
                    cv2.imwrite(str(path), frame)
                    up, down = self._pending
                    self.events.append(CameraEvent(round(quiet_since, 3), up, down, str(path)))
                    moving = False
                    quiet_since = None
                    if len(self.events) >= config.MAX_MONTAGE_FRAMES - 1:
                        break
        finally:
            capture.release()


def build_montage(first_frame, events: list[CameraEvent], output: Path) -> Path:
    """Tile the opening frame and each settled frame into one labelled image.

    One contact sheet with timestamps asks far less of a small vision model than a
    sequence of separate images.
    """
    cv2 = _cv2()
    tiles = []
    if first_frame is not None:
        tiles.append((0.0, first_frame))
    for event in events:
        frame = cv2.imread(event.frame_path)
        if frame is not None:
            tiles.append((event.time_s, frame))
    if not tiles:
        raise CameraError("no frames to assemble")

    height, width = tiles[0][1].shape[:2]
    scale = min(1.0, 420 / max(width, 1))
    tile_width, tile_height = int(width * scale), int(height * scale)
    columns = min(3, len(tiles))
    rows = (len(tiles) + columns - 1) // columns

    canvas = np.zeros((rows * tile_height, columns * tile_width, 3), dtype=np.uint8)
    for index, (at, frame) in enumerate(tiles):
        tile = cv2.resize(frame, (tile_width, tile_height))
        cv2.putText(tile, f"t={at:.1f}s", (10, 28), cv2.FONT_HERSHEY_SIMPLEX,
                    0.8, (255, 255, 255), 2, cv2.LINE_AA)
        row, column = divmod(index, columns)
        canvas[row * tile_height:(row + 1) * tile_height,
               column * tile_width:(column + 1) * tile_width] = tile

    output.parent.mkdir(parents=True, exist_ok=True)
    cv2.imwrite(str(output), canvas)
    return output


def describe(recorder: Recorder, case, vlm) -> CameraReport:
    """Assemble what the recorder captured and have the vision model describe it."""
    if recorder.error:
        return CameraReport.unavailable(recorder.error)
    if recorder.first_frame is None:
        return CameraReport.unavailable("the camera captured no frames")

    started = time.monotonic()
    try:
        montage = build_montage(
            recorder.first_frame, recorder.events, recorder.output_dir / "montage.jpg"
        )
    except CameraError as problem:
        return CameraReport.unavailable(str(problem))

    description = vlm.describe(montage, case) if vlm else ""
    return CameraReport(
        available=bool(description),
        description=description,
        events=recorder.events,
        montage_path=str(montage),
        seconds=time.monotonic() - started,
        note="" if description else "no vision model was loaded",
    )