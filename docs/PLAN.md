# Project 5 plan: first TinyML model on the STM32F407

A motion-state classifier running as `infer_task` on the Project 4 FreeRTOS system ([stm32f4-rtos-datalogger](https://github.com/edgeaiguy/stm32f4-rtos-datalogger), tag `v4.0`, commit `a971a37`). Trained in Keras on the laptop, quantized to int8, deployed with TensorFlow Lite Micro, then compared against X-CUBE-AI. Every cost is measured against `v4.0`.

Plan written 2026-12-08. Status last updated 2026-12-08.

## Status

**Current milestone: pre-work.** The Project 4 tree is imported and trimmed, the build is clean, and the open questions are decided. Hardware bring-up of the prototype is next, then `m1-data`.

| Milestone | State |
|---|---|
| Hardware bring-up (`bringup-runbook.md`) | Not started |
| `m1-data` | Not started |
| `m2-train` | Not started |
| `m3-quantize` | Not started |
| `m4-deploy` | Not started |
| `m5-measure` | Not started |
| `m6-toolchain` | Not started |
| `v5.0` | Not started |

### Pre-work checklist

- [x] Repo created, description set, Project 4 `v4.0` imported (`03c30fe`)
- [x] Trim: Project 4 figures, figure scripts and pycache removed; build target renamed to `stm32f4-tinyml-classifier`
- [x] `make clean && make` without warnings: 69380 text, 1392 data, 16928 bss (the `v4.0` baseline)
- [x] Open questions decided (see Decisions)
- [x] `make flash` and the console on `/dev/ttyUSB0` confirmed (2026-12-09): BMP280 0x58, ADXL345 0xE5, SDHC card, 0 errors, 0 gaps, 0 drops
- [ ] Colab notebook for training and conversion (TensorFlow does not run on the laptop: no AVX), and a `.venv` with numpy and matplotlib for the host tools

### `m1-data` checklist

- [ ] Prototype bring-up passed (R1 to R7 in `bringup-runbook.md`)
- [ ] LSM6DS3 driver on I2C1 (accel and gyro, 104 Hz), replacing the ADXL345 path in `accel_task`
- [ ] CSV schema extended with gyro columns and a `label` column
- [ ] Label control: user button cycles the class, LEDs show it; CLI `label <class>` as the second path (CLI verified on the board, button and LEDs pending)
- [x] `tools/window.py` cuts a session into labelled windows, dropping 1 s around each label change (tested on a synthetic session; real session pending)
- [ ] Recording protocol written down (classes, conditions, minutes per session)
- [ ] Sessions recorded: 5 per class, about 2 minutes each, split by session into 3 train, 1 validation, 1 test
- [ ] `check_log.py` run over every session
- [ ] Tag `m1-data`

### `m2-train` checklist

- [ ] Feature baseline on the host (decision tree or small dense on hand-made features)
- [ ] MLP on the raw window
- [ ] 1D CNN on the raw window
- [ ] Accuracy on the held-out session and a confusion matrix for each
- [ ] Tag `m2-train`

### `m3-quantize` checklist

- [ ] TensorFlow Lite conversion of each model
- [ ] Post-training int8 quantization with a representative dataset
- [ ] Quantization-aware training
- [ ] Accuracy of each against its float model
- [ ] Tag `m3-quantize`

### `m4-deploy` checklist

- [ ] TensorFlow Lite Micro vendored under `Lib/`, pinned to a commit, with CMSIS-NN kernels
- [ ] C++17 rules in the Makefile (`-fno-exceptions -fno-rtti`), `extern "C"` wrapper
- [ ] MLP as a `const` array in flash, tensor arena in a static buffer (CCM allowed, never a DMA target)
- [ ] `infer_task` assembles windows from `infer_q`, subtracts the per-axis mean, scales and quantizes with the model's input scale and zero-point, calls `Invoke()`
- [ ] Predicted class printed on the console
- [ ] On-device output matches golden vectors computed on the host
- [ ] `infer_task` stack sized by high-water mark (stub uses 448 B)
- [ ] Tag `m4-deploy`

### `m5-measure` checklist

- [ ] CNN deployed as a second model
- [ ] Inference time per window (DWT) and `stats` CPU share at 16 MHz
- [ ] List every constant the PLL change touches (SPI baud rates, I2C timing, USART baud, TIM2 prescaler and run-time stats, DWT cycles-to-microseconds, flash wait states, APB prescalers)
- [ ] Clock to 168 MHz and repeat the measurements
- [ ] Flash and RAM of the model, the runtime and the arena
- [ ] Sample jitter and latency unchanged, no drops or gaps, 5/20/100 Hz CPU table redone
- [ ] Figures in the Project 4 style on `tools/figstyle.py`
- [ ] Tag `m5-measure`

### `m6-toolchain` checklist

- [ ] X-CUBE-AI on the same model: size, latency, workflow
- [ ] Hand-rolled dense int8 C as a third point (optional)
- [ ] Tag `m6-toolchain`

## Hardware

| Part | Role |
|---|---|
| STM32F407G-DISC1 | Target, 16 MHz HSI until `m5-measure` |
| NOYITO LSM6DS3 | Prototype IMU: 3-axis accel plus 3-axis gyro, I2C1 (PB6/PB7) at address 0x6A, replaces the ADXL345 for data collection |
| SD card on SPI2 | Session logging, unchanged from Project 4 |
| Power bank | Untethered recording once the prototype is boxed |

## Decisions

| # | Decision |
|---|---|
| Classes | still, held, shake, tap, other. Tilt and carried are out. The classes are placeholders to prove the pipeline: Projects 6 to 8 move to 4 to 6 distinct hand gestures as the flagship vocabulary |
| Window | 64 samples at 104 Hz, about 615 ms, 6 channels (3 accel, 3 gyro), so 384 inputs. 50% overlap when cutting training windows within a session, none on the device |
| Data | 5 sessions per class, about 2 minutes each. Split by session: 3 train, 1 validation (tuning), 1 test (looked at once). Sessions are separate recordings with the condition changed (orientation, hand, grip, re-mounting) |
| Labelling | Two paths, both writing a `label` column: user button with LEDs for untethered use, CLI `label <class>` when tethered |
| Input scaling | Subtract each channel's mean over the window to remove gravity and offset, then divide by one fixed constant per sensor type. A fixed constant keeps amplitude (shake against held). The int8 input scale and zero-point are read from the model at runtime |
| Models | Three candidates: a feature baseline, an MLP on the raw window, a 1D CNN on the raw window. The feature set (mean, RMS, min/max, zero-crossings, maybe std or peak-to-peak) is settled once data lands. Pick on accuracy, then flash, RAM and latency |
| Deployment | MLP first in `m4-deploy`, CNN as a second model in `m5-measure`; if the CNN costs too much time it stays a host-only result |
| Quantization | Post-training first, then quantization-aware training, compared on each model |
| Toolchain | TensorFlow Lite Micro vendored under `Lib/` like the FreeRTOS kernel, first. X-CUBE-AI in `m6-toolchain` |
| Energy | No PPK2 for this project; revisit for Project 7 |

## Measurements

Baseline is `v4.0`. The full 5/20/100 Hz CPU and jitter tables are in the Project 4 plan at that tag.

| Measurement | `v4.0` | MLP | CNN |
|---|---|---|---|
| text / data / bss (B) | 69380 / 1392 / 16928 | | |
| Model size in flash (B) | | | |
| Tensor arena (B) | | | |
| Inference time at 16 MHz (µs) | | | |
| Inference time at 168 MHz (µs) | | | |
| `infer_task` CPU share | stub | | |
| Accuracy, float, held-out session | | | |
| Accuracy, int8 post-training | | | |
| Accuracy, int8 quantization-aware | | | |
| Accuracy, on device against golden vectors | | | |

Targets to track from the start: model under 100 KB, inference under 20 ms.

## Layout

Inherited from Project 4: `Src/app` (tasks), `Src/drivers`, `Inc`, `Lib` (FreeRTOS kernel, FatFs; never edited), `tools`. Project 5 adds the LSM6DS3 driver, the TensorFlow Lite Micro tree under `Lib/`, and Python tools for windowing and training.

## Open items

- TensorFlow needs AVX and the laptop CPU (Pentium 6405U) has none: training and conversion run on Colab, so data and model files move in and out of it. Check the converter version on Colab against the one used for the C array
- Final feature set for the baseline, once data lands
- Figure scripts in the Project 4 style (`fig_*.py` on `tools/figstyle.py`): copy from `stm32f4-rtos-datalogger` at `v4.0` as a starting point
- Whether to ship one model through the whole pipeline or ship the most efficient of the three, decided after `m2-train`
- LSM6DS3 FIFO: Project 4 had no FIFO on the ADXL345; decide whether the driver uses the LSM6DS3's

## Working conventions

- Commits are plain messages with the `arm-none-eabi-size` numbers when sizes change
- `make clean && make` stays warning-free; `Lib/` is never edited
- Long rationale, captures, notes and prompts live in `~/src/edgeaiguy/docs/stm32f4-tinyml-classifier/`
- `docs/decisions.md` is the dated trail of small decisions: append an entry when one is made
- Every change is explained, built, flashed and verified on the board before the next
