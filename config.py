"""Every setting for the harness. Plain constants, no config files to parse."""

from pathlib import Path

ROOT = Path(__file__).resolve().parent
DATASET = ROOT / "data" / "EmbedBench.json"
RESULTS = ROOT / "results"
LOGS = ROOT / "logs"
WORKSPACE = ROOT / "logs" / "workspace"
FIRMWARE = ROOT / "firmware" / "sampler"


# Which board runs the model's code. This appears in the prompt, so it stays a
# Mega to match the benchmark.
DEVICE_FQBN = "arduino:avr:mega"

# Which board does the probing. Yours, not the experiment's, so any board works.
# An Uno is fine for bring-up; swap to a Mega for the ten-pin bar graph cases.
SAMPLER_FQBN = "arduino:avr:uno"

# Ports are matched by USB serial number, never by enumeration order: with two
# boards on a hub, a replug swaps /dev/cu.usbmodem* and the model's sketch would
# land on the sampler. Read these off the Boards page.
DEVICE_SERIAL = "955363338303517160A1"
SAMPLER_SERIAL = "55632313838351B0B1E1"

SAMPLER_BAUD = 500000

# Sampler pins by role, per board. Pulse pins must support pulseIn; reset is held
# high-impedance except during the reset pulse.
SAMPLER_PINS = {
    "arduino:avr:uno": {
        "read": ["4", "5", "6", "7"],
        # Duty and pulse pins are timed with pulseIn rather than interrupted, so any
        # input pin will do.
        "duty": ["11", "12"],
        "pulse": ["8"],
        "press": ["9", "10"],
        "analog_out": ["3"],
        "reset": "2",
    },
    # On a Mega only PB0-7 (10-13, 50-53), PJ0-1 (14-15) and PK0-7 (A8-A15) can
    # raise a pin-change interrupt. Pins 22-43 cannot, so they are useless for
    # capturing edges however convenient the numbering looks.
    "arduino:avr:mega": {
        "read": ["A8", "A9", "A10", "A11", "A12", "A13", "A14", "A15",
                 "53", "52", "51", "50", "10", "11", "12", "13"],
        "duty": ["22", "23", "24", "25", "26", "27"],
        "pulse": ["30", "31", "32"],
        "press": ["33", "34", "35"],
        # Driving an analog level needs PWM, which is 2-13 and 44-46.
        "analog_out": ["44", "45", "46"],
        "reset": "36",
    },
}


# Four models give two axes at once: size, and coding-tuned against general at a
# matched size. MLX because bitsandbytes is CUDA-only and will not quantize on
# Apple Silicon.
MODELS = {
    "coder-1.5b": "mlx-community/Qwen2.5-Coder-1.5B-Instruct-4bit",
    "coder-7b": "mlx-community/Qwen2.5-Coder-7B-Instruct-4bit",
    "general-1.7b": "mlx-community/Qwen3-1.7B-4bit",
    "general-8b": "mlx-community/Qwen3-8B-4bit",
}
DEFAULT_MODEL = "coder-7b"

VLM_MODEL = "mlx-community/Qwen3-VL-4B-Instruct-4bit"

MAX_NEW_TOKENS = 2048
# Greedy keeps the build gate byte-identical across conditions, which is what makes
# the comparison paired.
TEMPERATURE = 0.0
SEED = 0


BUILD_ATTEMPTS = 3
BEHAVIOR_ATTEMPTS = 5
# Raw AVR-GCC output is mostly include traces; a small model spends its whole
# context on them and misses the error.
MAX_COMPILER_ERRORS = 5
# Grace beyond the observation window before the sampler is declared hung.
OBSERVE_TIMEOUT_S = 15.0


CAMERA_ENABLED = True
CAMERA_INDEX = 0
CAMERA_WIDTH = 1280
CAMERA_HEIGHT = 720
CAMERA_FPS = 30
# Manual exposure, in OpenCV's log2-seconds scale: -6 is about 1/64 s. Less
# negative is brighter. Fixed rather than automatic, because auto-exposure would
# re-expose the whole scene the moment an LED lights and ruin the differencing.
CAMERA_EXPOSURE = -6
# How many indices to probe when listing cameras. macOS reports an error for every
# index past the last real device, so probing stops after two misses in a row.
CAMERA_PROBE_LIMIT = 6

# Every frame is scaled to this width before differencing, so the detector behaves
# the same whether the camera sits 20 cm or 40 cm from the board.
ANALYSIS_WIDTH = 320
# Sensor grain is single-pixel, so a light blur removes it while leaving a real
# change untouched.
BLUR_KERNEL = 3
# Per-pixel intensity change counted as an event. Well above grain.
TEMPORAL_CONTRAST_THRESHOLD = 50
# Detection works on the most-changed 16x16 block rather than the whole frame. A
# total pixel count shrinks as the camera moves back; one block stays saturated.
BLOCK_SIZE = 16
# Fraction of a block's pixels that must change for the block to count.
BLOCK_CHANGE_FRACTION = 0.25
# How long activity must stay low before the scene counts as settled. Waiting for
# motion to stop rather than start photographs a servo where it came to rest
# instead of mid-sweep.
SETTLE_MS = 200
MAX_MONTAGE_FRAMES = 6


# Settings the interface can change are kept in a small file beside the code, so
# picking a camera does not mean editing this one.
SETTINGS_FILE = ROOT / "settings.json"
TUNABLE = ("CAMERA_INDEX", "CAMERA_ENABLED", "CAMERA_EXPOSURE",
           "BLOCK_CHANGE_FRACTION", "TEMPORAL_CONTRAST_THRESHOLD",
           "PIN_MODE", "DEFAULT_MODEL")


def load_settings() -> None:
    import json
    if not SETTINGS_FILE.exists():
        return
    try:
        saved = json.loads(SETTINGS_FILE.read_text(encoding="utf-8"))
    except json.JSONDecodeError:
        return
    for key, value in saved.items():
        if key in TUNABLE:
            globals()[key] = value


def save_setting(key: str, value) -> None:
    import json
    if key not in TUNABLE:
        raise ValueError(f"{key} is not a tunable setting")
    saved = {}
    if SETTINGS_FILE.exists():
        try:
            saved = json.loads(SETTINGS_FILE.read_text(encoding="utf-8"))
        except json.JSONDecodeError:
            saved = {}
    saved[key] = value
    SETTINGS_FILE.write_text(json.dumps(saved, indent=2), encoding="utf-8")
    globals()[key] = value


# Stratified over the signal-class taxonomy, five per complexity level.
EVAL_CASES = [1, 8, 11, 20, 21, 5, 12, 92, 35, 90, 103, 10, 77, 37, 124]

# LED and button only, for breadboard bring-up before the full set.
BRINGUP_CASES = [19, 1, 5]

CONDITIONS = ["A0", "A1", "A2", "A3", "A4"]

CONDITION_LABEL = {
    "A0": "single generation, no repair",
    "A1": "build gate only",
    "A2": "build gate plus pin traces",
    "A3": "build gate plus camera",
    "A4": "build gate plus traces and camera",
}


# "keep" leaves the benchmark's published pins alone, which is what you want for
# bring-up on an Uno sampler. "disjoint" gives every component its own pins so no
# unrelated component activates during a camera run, needed once several
# components share a board.
PIN_MODE = "keep"

# Applied last so anything chosen in the interface wins over the defaults above.
load_settings()
