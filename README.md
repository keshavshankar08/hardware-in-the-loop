# MMHL: Multi-Modal Hardware-in-the-Loop Feedback for Agentic Embedded Firmware Generation

[![Paper](https://img.shields.io/badge/paper-PDF-b31b1b.svg)](docs/MMHL.pdf)
[![Python 3.11](https://img.shields.io/badge/python-3.11-blue.svg)](https://www.python.org/downloads/)

An LLM writes Arduino firmware, we flash it to a real board, and we watch what the board actually does through two independent channels: an interrupt-driven electrical probe on the pins, and a camera described by a vision model. Those observations are turned into plain text and handed back to the model so it can repair its own code. No simulator is involved anywhere. Evaluated on 15 **EmbedBench** circuits, 4 open-weight models, 5 feedback conditions, 297 runs.

![MMHL Pipeline](docs/pipeline.png)

## Quick Start

**Hardware:** Arduino Mega (device under test), Arduino Uno (probe and stimulus), powered USB hub, fixed webcam, breadboard fixture with two of each component, separate supply for servos, common ground between boards.

1. Clone the repository
2. Install dependencies:
`pip install -r requirements.txt`
3. Install the toolchain:
`brew install arduino-cli && arduino-cli config init && arduino-cli core install arduino:avr && arduino-cli lib install Servo`
4. Run the interface:
`python app.py`
5. Open the Boards page, copy both USB serial numbers into `DEVICE_SERIAL` and `SAMPLER_SERIAL` in `config.py`, reload, flash `sampler.ino`.
6. Pick a case, follow the wiring checklist, pick a model and conditions, press Start.

Start with case 5 (one LED, one button, three probe wires). It exercises the whole pipeline including input injection.

## Directory Structure
```
.
├── data/              # EmbedBench.json, the 126-case benchmark
├── firmware/sampler/  # Probe firmware
├── runs/              # Output, one directory per trial (logs, results, figures)
├── templates/         # Web interface
├── app.py             # The web interface, and the only thing you start
├── config.py          # Every setting
└── requirements.txt   # Python dependencies
```

## Feedback Conditions
Compiling is a gate, not a feedback channel. It is identical in all five conditions, so every condition starts from the same compiling sketch. Only what the model is shown after an attempt varies.

| | Shown after each attempt | Tests |
|---|---|---|
| A0 | Nothing, one attempt | Baseline |
| A1 | Compiler output | Prior work |
| A2 | Measured pin traces | H1 |
| A3 | Camera image, described by a VLM | H2 |
| A4 | Pin traces and camera | H2 |

## Results

| A0 | A1 | A2 | A3 | A4 |
|---|---|---|---|---|
| 5/59 | 5/59 | 8/59 | 11/60 | 12/60 |

Compiler feedback solved nothing a single blind attempt did not already solve. Physical feedback more than doubled the circuits solved. Clocked serial cases were never solved, and the smallest model gained nothing. See the paper for the full breakdown by signal class and failure category.

## Pipeline

1. `embedbench.py` loads a case and builds the prompt, `fixture.py` remaps the schematic onto the fixed fixture pin map.
2. `model.py` generates a sketch locally through MLX, `board.py` compiles and flashes it. Up to 5 build attempts.
3. The probe pulses RESET at GO, then records pin edges by interrupt and times PWM and servo pins every 200 ms. `camera.py` differences consecutive frames and keeps one full frame once the scene settles.
4. `measure.py` converts traces to component values, grades against `expected.py`, and writes the feedback text. Up to 5 repair attempts.
5. `analyze.py` and `figures.py` produce the tables and plots.

Grading uses the electrical channel only, so a VLM that misreads the board can mislead the agent but cannot change a result. The model is told what the device did, never which check failed.

## Notes

1. Boards are matched by USB serial number, not port order, since two identical boards would swap on a replug.
2. The camera must run with locked exposure. With auto exposure, an LED turning on re-exposes the whole scene and frame differencing stops meaning anything. `camera.open_camera` handles this.
3. The benchmark's tests are prose, not executable code, and the test scripts are not in the public release. `expected.py` is the missing half, roughly 52 assertions written by hand.

## Citing

This is an unpublished technical report, not a peer-reviewed paper. If it is useful to you:

```bibtex
@misc{shankar2026mmhl,
  title  = {Multi-Modal Hardware-in-the-Loop Feedback for Agentic Embedded Firmware Generation},
  author = {Shankar, Keshav and Kaiser, Tomas and Nayyar, Neil},
  year   = {2026},
  note   = {Technical report, University of Pittsburgh},
  url    = {https://github.com/<user>/hardware-in-the-loop}
}
```