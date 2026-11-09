# HIL

Hardware-in-the-loop feedback for LLM firmware generation, built on EmbedBench
(EmbedAgent, ICSE 2026).

**Question.** Does independent physical observation of a real device improve an
LLM's ability to repair firmware, and which observation modality catches which kind
of bug? No simulator is involved anywhere.

## Conditions

Compiling is a gate, not a feedback modality: nothing can be flashed or observed
until the sketch builds. The gate is identical in every condition and runs once per
case, so all five fork from the same compiling sketch.

| | Feedback after flashing |
|---|---|
| A0 | none, single generation |
| A1 | stops at the build gate |
| A2 | pin traces |
| A3 | camera, described by a vision model |
| A4 | both |

A1 stands in for prior work: EmbedAgent's published numbers are one-shot with no
loop, and its compiler-feedback variant was only evaluated on the cross-platform
setting, never on Setting 1.

## Setup

    pip install -r requirements.txt
    brew install arduino-cli
    arduino-cli config init
    arduino-cli core install arduino:avr
    arduino-cli lib install Servo
    python app.py

Then, in order:

1. **Boards page** — plug both boards into the hub, copy the serial numbers into
   `DEVICE_SERIAL` and `SAMPLER_SERIAL` in `config.py`, reload, flash `sampler.ino`.
2. **Cases page** — pick a bring-up case.
3. **Case page** — follow the wiring checklist, tick the boxes.
4. **Run page** — pick a model and conditions, press Start, walk away.
5. **Results page** — tables, and a CSV when you want one.

## Files

| | |
|---|---|
| `app.py` | the web interface, and the only thing you start |
| `config.py` | every setting |
| `common.py` | shared types |
| `embedbench.py` | loads the dataset, builds EmbedAgent's prompt |
| `fixture.py` | pin map, sampler probe plan, wiring checklist |
| `expected.py` | hand-written expected states |
| `board.py` | arduino-cli and the sampler serial protocol |
| `camera.py` | capture, temporal contrast, montage |
| `measure.py` | trace to values to pass/fail, and the feedback text |
| `model.py` | MLX model loading |
| `experiment.py` | the two-stage loop, with resume |
| `analyze.py` | results tables |
| `firmware/sampler/sampler.ino` | sampler firmware |

## Things that are easy to get wrong

**The benchmark's tests are prose, not executable.** Servo angles appear as `0`,
`'0°'` and `'0 degrees'`; LEDs as `'on'`, `1` and `'brightness 255'`; a quarter of
the timestamps are phrases like "after first button press". The executable test
scripts are not in the public release, so `expected.py` is the missing half of the
benchmark and has to be written by hand, about 52 assertions for the full set.

**Potentiometer values are fractional in some cases.** Several rows write positions
from 0 to 1 rather than raw 0-1023 counts, so `pot1_value: 1` means the wiper is at
maximum.

**Case 10's published tests contradict its task text.** The task says LEDs light
from pin A10 upward; test 2 asserts A10 is off at a low position, and its
description is truncated mid-sentence in the dataset. Only the unambiguous tests
should be asserted until the team decides.

**The reset line is not optional.** Uploading reboots the device, but the computer
then has to close that port and talk to the sampler, so sampling would otherwise
begin seconds into the device's run and every absolute timestamp would be measured
at the wrong moment. The sampler pulses RESET at GO and starts its clock once the
bootloader hands over.

**Lock the camera's exposure.** With automatic exposure an LED turning on makes the
camera re-expose the whole scene, every pixel shifts, and differencing stops
meaning anything. `camera.open_camera` does this; it is the single thing most
likely to break the camera path.

**Grading never uses the camera.** Verdicts come from the electrical trace alone,
so a vision model that misreads the board can mislead the agent but cannot change a
result. The feedback text is also kept clear of grading: the model is told what the
device did, never which check failed.

**Boards are matched by USB serial number.** Port order is not stable, and with two
identical Megas a replug would swap the device under test and the sampler.

## Bring-up

Start with the three LED-and-button cases, in this order:

- **5** — LED plus button. Three sampler wires: reset, one drive line, one read
  line. Exercises the whole pipeline including input injection.
- **19** — one LED, open-loop timing.
- **1** — two LEDs, absolute timestamps over 22 seconds.

Use `PIN_MODE = "keep"` and an Uno sampler for these; the disjoint map puts buttons
on Mega pin 40, which an Uno does not have.

On LED-only circuits the camera can only see on and off, which the traces already
resolve exactly, so A2 and A3 will tie. That is expected. Complementarity only
appears on seven-segment digits, bar graph levels and servo angles.
