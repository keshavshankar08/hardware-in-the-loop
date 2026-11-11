"""Camera capture, event detection, and the contact sheet."""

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


def busiest_block_box(contrast: np.ndarray, block: int = None) -> tuple[int, int, int, int]:
    """Pixel box of the most-changed block, in the analysis frame's coordinates."""
    block = config.BLOCK_SIZE if block is None else block
    changed = (contrast != 127).astype(np.uint16)
    height, width = changed.shape
    rows, columns = height // block, width // block
    if rows == 0 or columns == 0:
        return 0, 0, width, height
    trimmed = changed[: rows * block, : columns * block]
    per_block = trimmed.reshape(rows, block, columns, block).sum(axis=(1, 3))
    row, column = divmod(int(per_block.argmax()), columns)
    return column * block, row * block, block, block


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
        self.opened_after_s = 0.0
        self._pending = (0, 0)
        self._activity: list[tuple[int, int, int, int]] = []
        self._started_at = 0.0
        self._thread: threading.Thread | None = None

    def start(self) -> None:
        # Timed from here rather than from inside the thread: opening the device and
        # discarding its settling frames takes most of a second, and that delay
        # would otherwise shift every timestamp earlier than it really was.
        self._started_at = time.monotonic()
        self.output_dir.mkdir(parents=True, exist_ok=True)
        # Frames from a previous run of the same attempt would otherwise sit
        # alongside this run's and look like they belong to it.
        for stale in self.output_dir.glob("*.jpg"):
            stale.unlink()
        self._thread = threading.Thread(target=self._record, daemon=True)
        self._thread.start()

    def wait(self, timeout: float = None) -> None:
        if self._thread:
            self._thread.join(timeout if timeout is not None else self.seconds + 15)

    def activity_box(self, frame_shape) -> tuple[int, int, int, int] | None:
        """A padded box around everything that changed, or None if nothing did.

        Cropping to this is what makes a component legible: an LED is a handful of
        pixels in a photograph of a whole bench, and no vision model can judge the
        colour or state of ten pixels.
        """
        if not self._activity:
            return None
        height, width = frame_shape[:2]
        left = min(x for x, _, _, _ in self._activity)
        top = min(y for _, y, _, _ in self._activity)
        right = max(x + w for x, _, w, _ in self._activity)
        bottom = max(y + h for _, y, _, h in self._activity)

        # Pad generously so the component is shown in context rather than isolated,
        # and keep a sane minimum so one small LED does not become a blurry crop.
        pad = max(int(0.12 * width), 80)
        left, top = max(0, left - pad), max(0, top - pad)
        right, bottom = min(width, right + pad), min(height, bottom + pad)

        # Components at opposite corners make the union box nearly the whole frame,
        # where cropping buys nothing and only distorts the aspect. Keep the frame
        # whole instead, and keep the fixture compact.
        if (right - left) * (bottom - top) > 0.7 * width * height:
            return None

        shortest = min(right - left, bottom - top)
        if shortest < 160:
            grow = (160 - shortest) // 2
            left, top = max(0, left - grow), max(0, top - grow)
            right, bottom = min(width, right + grow), min(height, bottom + grow)
        return left, top, right - left, bottom - top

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
        started = self._started_at or time.monotonic()
        self.opened_after_s = time.monotonic() - started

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
                    # Keep where it changed, in full-frame coordinates, so the
                    # montage can be cropped to the part of the bench that moved.
                    scale = frame.shape[1] / gray.shape[1]
                    x, y, w, h = busiest_block_box(contrast)
                    self._activity.append((
                        int(x * scale), int(y * scale),
                        int(w * scale), int(h * scale),
                    ))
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


def build_montage(first_frame, events: list[CameraEvent], output: Path,
                  crop: tuple[int, int, int, int] = None) -> Path:
    """Tile the opening frame and each settled frame into one labelled image.

    One contact sheet with timestamps asks far less of a small vision model than a
    sequence of separate images.
    """
    cv2 = _cv2()
    def framed(image):
        if crop is None:
            return image
        x, y, w, h = crop
        return image[y:y + h, x:x + w]

    tiles = []
    if first_frame is not None:
        tiles.append((0.0, framed(first_frame)))
    for event in events:
        frame = cv2.imread(event.frame_path)
        if frame is not None:
            tiles.append((event.time_s, framed(frame)))
    if not tiles:
        raise CameraError("no frames to assemble")

    height, width = tiles[0][1].shape[:2]
    scale = min(1.0, 420 / max(width, 1))
    tile_width, tile_height = int(width * scale), int(height * scale)
    # Near-square, so six frames tile 3x2 rather than 6x1. A long strip forces a
    # vision model to resolve each tile at a fraction of the image's height.
    import math

    columns = max(1, math.ceil(math.sqrt(len(tiles))))
    rows = math.ceil(len(tiles) / columns)

    canvas = np.zeros((rows * tile_height, columns * tile_width, 3), dtype=np.uint8)
    for index, (at, frame) in enumerate(tiles):
        tile = cv2.resize(frame, (tile_width, tile_height))
        label = f"t={at:.1f}s"
        (text_width, text_height), baseline = cv2.getTextSize(
            label, cv2.FONT_HERSHEY_SIMPLEX, 0.8, 2)
        # Filled box behind the text: white alone vanishes against a breadboard and
        # black vanishes against the bench, so neither is safe on its own.
        cv2.rectangle(tile, (6, 6), (14 + text_width, 18 + text_height + baseline),
                      (0, 0, 0), -1)
        cv2.putText(tile, label, (10, 14 + text_height), cv2.FONT_HERSHEY_SIMPLEX,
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
    crop = recorder.activity_box(recorder.first_frame.shape)
    try:
        montage = build_montage(
            recorder.first_frame, recorder.events,
            recorder.output_dir / "montage.jpg", crop=crop,
        )
    except CameraError as problem:
        return CameraReport.unavailable(str(problem))

    reply = vlm.describe(montage, case) if vlm else None
    description = reply.text if reply else ""
    return CameraReport(
        available=bool(description),
        description=description,
        prompt_tokens=reply.prompt_tokens if reply else 0,
        reply_tokens=reply.reply_tokens if reply else 0,
        events=recorder.events,
        montage_path=str(montage),
        seconds=time.monotonic() - started,
        note="" if description else "no vision model was loaded",
    )
