"""Settings for the harness."""

from pathlib import Path

ROOT = Path(__file__).resolve().parent
DATASET = ROOT / "data" / "EmbedBench.json"

# Change this identifier for each new experimental trial.
TRIAL = "trial_04"

RESULTS = ROOT / "runs" / TRIAL / "results"
LOGS = ROOT / "runs" / TRIAL / "logs"
WORKSPACE = LOGS / "workspace"
FIRMWARE = ROOT / "firmware" / "sampler"


# Runs the model's code. Named in the prompt, so it stays a Mega.
DEVICE_FQBN = "arduino:avr:mega"
# Does the probing. Any board; an Uno is enough for small circuits.
SAMPLER_FQBN = "arduino:avr:mega"

# Matched by USB serial number, never by port order. Read these off the Boards page.
DEVICE_SERIAL = "14533303731351F08191"
SAMPLER_SERIAL = "955363338303517160A1"

SAMPLER_BAUD = 500000
# Time for the sampler to boot after opening the port resets it.
SAMPLER_BOOT_WAIT_S = 2.5

# Sampler pins by role. Read pins must support a pin-change interrupt; analog_out
# pins must support PWM. Pins 0 and 1 are left for serial.
SAMPLER_PINS = {
    "arduino:avr:uno": {
        "read": ["12", "13", "A0", "A1", "A2", "A3", "A4", "A5"],
        "duty": ["10", "11"],
        "pulse": ["9"],
        "press": ["7", "8"],
        "analog_out": ["3", "5", "6"],
        "reset": "2",
    },
    # Only PB0-7 (10-13, 50-53) and PK0-7 (A8-A15) can raise a pin-change
    # interrupt on a Mega; pins 22-43 cannot.
    "arduino:avr:mega": {
        "read": ["A8", "A9", "A10", "A11", "A12", "A13", "A14", "A15",
                 "53", "52", "51", "50", "10", "11", "12", "13"],
        "duty": ["22", "23", "24", "25", "26", "27"],
        "pulse": ["30", "31", "32"],
        "press": ["33", "34", "35"],
        "analog_out": ["44", "45", "46"],
        "reset": "36",
    },
}


MODELS = {
    "coder-1.5b": "mlx-community/Qwen2.5-Coder-1.5B-Instruct-4bit",
    "coder-7b": "mlx-community/Qwen2.5-Coder-7B-Instruct-4bit",
    "general-1.7b": "mlx-community/Qwen3-1.7B-4bit",
    "general-8b": "mlx-community/Qwen3-8B-4bit",
}
DEFAULT_MODEL = "coder-7b"
VLM_MODEL = "mlx-community/Qwen3-VL-4B-Instruct-4bit"

MAX_NEW_TOKENS = 4096
# Reasoning models need more room before they reach any code.
MAX_NEW_TOKENS_BY_MODEL = {"general-1.7b": 8192, "general-8b": 8192}
# Qwen3's reasoning block, off: it costs thousands of tokens and truncates sketches.
THINKING_ENABLED = False
# Greedy decoding, so the shared build gate is identical across conditions.
TEMPERATURE = 0.0
SEED = 0


BUILD_ATTEMPTS = 3
BEHAVIOR_ATTEMPTS = 5
MAX_COMPILER_ERRORS = 5
# Grace beyond the observation window before the sampler is declared hung.
OBSERVE_TIMEOUT_S = 15.0
# A pass must reproduce this many times before it counts, since a sketch whose
# timing races the input length can pass by luck.
OBSERVE_REPEATS = 2
# Input times move by up to this much each attempt, so a sketch cannot satisfy the
# checks with a clock instead of reading the pin. Set to 0 to apply times as written.
INPUT_JITTER_S = 0.8


CAMERA_ENABLED = True
CAMERA_INDEX = 0
CAMERA_WIDTH = 1280
CAMERA_HEIGHT = 720
CAMERA_FPS = 30
# Manual exposure in stops; less negative is brighter. Fixed, because auto-exposure
# re-exposes the whole scene when an LED lights and ruins the frame differencing.
CAMERA_EXPOSURE = -6
CAMERA_PROBE_LIMIT = 6
# Frames are scaled to this width before differencing, so detection behaves the
# same at any camera distance.
ANALYSIS_WIDTH = 640
BLUR_KERNEL = 3
# Per-pixel intensity change counted as an event, above sensor grain.
TEMPORAL_CONTRAST_THRESHOLD = 25 #original 50
BLOCK_SIZE = 16
# Fraction of the busiest block that must change to count as an event.
BLOCK_CHANGE_FRACTION = 0.15
# How long activity must stay low before the scene counts as settled.
SETTLE_MS = 200
MAX_MONTAGE_FRAMES = 6


# Stratified over the signal-class taxonomy, five per complexity level.
CASES = [1, 8, 11, 20, 21, 5, 12, 92, 35, 90, 103, 10, 77, 37, 124]

CONDITIONS = ["A0", "A1", "A2", "A3", "A4"]
CONDITION_LABEL = {
    "A0": "single generation, no repair",
    "A1": "build gate only",
    "A2": "build gate plus pin traces",
    "A3": "build gate plus camera",
    "A4": "build gate plus traces and camera",
}

# "keep" uses the benchmark's pins; "disjoint" gives each component its own.
PIN_MODE = "keep"

# Optional reference material added to the first prompt.
REFERENCE_ENABLED = False
REFERENCE_DIR = ROOT / "reference"

# Settings the interface can change.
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


load_settings()
