"""Loading and calling the local models.

MLX rather than transformers plus bitsandbytes, because bitsandbytes is CUDA-only
and will not quantize on Apple Silicon. The mlx-community organisation publishes
pre-quantized builds of everything in config.MODELS.

Loading is deferred until the first call so the UI can list models without pulling
several gigabytes of weights.
"""

import time
from dataclasses import dataclass, field
from pathlib import Path

import config


@dataclass
class Reply:
    text: str
    prompt_tokens: int = 0
    reply_tokens: int = 0
    seconds: float = 0.0
    # Captured when the model emits a reasoning block, so the analysis can look at
    # whether it spends its budget on the feedback or on re-deriving the task.
    reasoning: str = ""

    @property
    def total_tokens(self) -> int:
        return self.prompt_tokens + self.reply_tokens


def _split_reasoning(text: str) -> tuple[str, str]:
    if "</think>" in text:
        head, _, tail = text.partition("</think>")
        return tail.strip(), head.replace("<think>", "").strip()
    return text, ""


class LanguageModel:
    def __init__(self, name: str = None) -> None:
        self.name = name or config.DEFAULT_MODEL
        self.model_id = config.MODELS.get(self.name, self.name)
        self._model = None
        self._tokenizer = None

    def describe(self) -> str:
        return f"{self.name} ({self.model_id})"

    def _load(self) -> None:
        if self._model is not None:
            return
        try:
            from mlx_lm import load
        except ImportError as error:
            raise RuntimeError(
                "mlx-lm is needed to run models locally on Apple Silicon; "
                "pip install mlx-lm"
            ) from error
        self._model, self._tokenizer = load(self.model_id)

    def generate(self, messages: list[dict]) -> Reply:
        self._load()
        from mlx_lm import generate
        from mlx_lm.sample_utils import make_sampler

        prompt = self._tokenizer.apply_chat_template(
            messages, tokenize=False, add_generation_prompt=True
        )
        started = time.monotonic()
        text = generate(
            self._model,
            self._tokenizer,
            prompt=prompt,
            max_tokens=config.MAX_NEW_TOKENS,
            sampler=make_sampler(temp=config.TEMPERATURE),
            verbose=False,
        )
        elapsed = time.monotonic() - started

        body, reasoning = _split_reasoning(text)
        return Reply(
            text=body,
            prompt_tokens=len(self._tokenizer.encode(prompt)),
            reply_tokens=len(self._tokenizer.encode(text)),
            seconds=elapsed,
            reasoning=reasoning,
        )


VLM_PROMPT = """# Role
You are a visual instrument reporting on photographs of an electronic circuit. You describe only what is visible, in a fixed format.

# Input
A contact sheet of still photographs of one circuit on a breadboard, ordered left to right then top to bottom. Each tile has its capture time printed in the top left corner.

The first tile, t=0.0s, is the reference state at the start of the run. Every later tile was captured because something in the circuit changed and then settled, so compare each tile against the first one.

# Components in this circuit
{components}

# Task
For each tile in order, report the visible state of every component listed above.

# Rules
- Report only what you can see. Never infer what the circuit is meant to do.
- LED: say lit or not lit, and the colour if lit.
- LED bar graph: say how many segments are lit, and which end they start from.
- Seven segment display: say which character is shown.
- Servo: say roughly which direction the arm points.
- RGB LED: say which colour it shows.
- If a component is not visible in a tile, write "not visible".
- Do not say whether the circuit is correct, working, or faulty.

# Output format
One line per tile and nothing else:
t=<time>s: <component id> <state>; <component id> <state>
"""


class VisionModel:
    def __init__(self, model_id: str = None) -> None:
        self.model_id = model_id or config.VLM_MODEL
        self._model = None
        self._processor = None

    def _load(self) -> None:
        if self._model is not None:
            return
        try:
            from mlx_vlm import load
        except ImportError as error:
            raise RuntimeError(
                "mlx-vlm is needed for the camera condition; pip install mlx-vlm, "
                "or leave CAMERA_ENABLED = False."
            ) from error
        self._model, self._processor = load(self.model_id)

    def describe(self, montage: Path, case) -> str:
        """Describe the contact sheet. Feedback text only; never reaches grading."""
        self._load()
        from mlx_vlm import generate
        from mlx_vlm.prompt_utils import apply_chat_template

        components = "\n".join(
            f"- {part.id}: {part.name}" for part in case.components
        )
        question = VLM_PROMPT.format(components=components)
        formatted = apply_chat_template(self._processor, self._model.config, question, num_images=1)
        output = generate(
            self._model, self._processor, formatted, [str(montage)],
            max_tokens=512, verbose=False,
        )
        return (output.text if hasattr(output, "text") else str(output)).strip()
