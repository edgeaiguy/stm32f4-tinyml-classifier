# Project 5 decisions log

Small decisions in the order they were made, with the reason and what was rejected. The current state lives in `docs/PLAN.md` in the repo; this file is the trail, for retracing steps and for the series outline.

## 2026-11-24

- **Repo description:** the pipeline-focused wording ("End-to-end TinyML on STM32F4: train, quantize to int8, deploy with TensorFlow Lite Micro and X-CUBE-AI on a FreeRTOS datalogger"). Rejected a shorter tagline and a motion-classifier-focused one.
- **Import:** Project 4 `v4.0` (`a971a37`) copied as the first commit, unmodified. Push needed the `github-edgeaiguy` SSH host alias, otherwise the default key authenticates as the other GitHub account.

## 2026-12-01

- **Trim:** removed Project 4's figures, `fig_*.py` scripts and `tools/__pycache__`; kept the reusable tools, `infer_task` and `Lib/`. Reason: the baseline lives in the Project 4 repo; figure scripts get copied back from `v4.0` as a starting point since Project 5 uses the same style.
- **Build target** renamed to `stm32f4-tinyml-classifier`.

## 2026-12-08

- **Classes:** still, held, shake, tap, other. Tilt (orientation is what mean removal throws away) and carried (a step is about 0.5 s, so a window holds about one) rejected. They are placeholders to prove the pipeline; the real gesture vocabulary is a Project 6 research item.
- **Sensor:** NOYITO LSM6DS3 (accel plus gyro) on I2C1 replaces the ADXL345 for data collection, so a window is 64 × 6 channels at 104 Hz, about 615 ms. Reason: gyro adds the rotation information gestures need.
- **Windows:** 50% overlap when cutting training windows within a session, none on the device to start.
- **Data split:** by session, 3 train, 1 validation, 1 test. Sessions differ by condition (orientation, hand, grip, re-mounting), not necessarily by day. Reason: windows within a recording are correlated, so a random split would leak.
- **Labelling:** user button with LEDs plus CLI `label <class>`, both writing a `label` column. Reason: the prototype will be untethered.
- **Input scaling:** per-window per-channel mean removal, then one fixed constant per sensor type. Reason: a fixed constant keeps amplitude, which separates shake from held.
- **Models:** feature baseline, MLP on the raw window and 1D CNN on the raw window all trained on the host. MLP deployed in `m4-deploy`, CNN in `m5-measure`. Reason: the CNN handles a tap landing anywhere in the window; running it in Project 5 gives Project 6 a working CNN workflow.
- **Quantization:** post-training first, then quantization-aware, both compared.
- **Toolchain:** TensorFlow Lite Micro vendored under `Lib/` first, X-CUBE-AI in `m6-toolchain`. PPK2 deferred to Project 7.
- **Training off-laptop:** TensorFlow crashes on import (illegal instruction) because the laptop's Pentium 6405U has no AVX. The CPU is soldered, so it cannot be swapped. Colab for `m2-train` and `m3-quantize`. Rejected: building TensorFlow from source without AVX (hours of compile time), buying another machine.
- **Decision log location:** this file lives in the repo under `docs/`, and new project repos include one from the first commit. Hardware wishlist gets an AVX2 PC / mini PC as a future local-training option.

## 2026-12-09

- **Label design:** a shared class index (`Inc/label.h`) is stamped into each accel sample by `accel_task` and written by the logger as a `label` column holding the class name (empty for none). Stamping at sample time keeps the label right even if the queue delays a row. Rejected: labelling in the logger at write time.
- **Button and LEDs:** PA0 cycles none, still, held, shake, tap, other. Red (PD14) is steady while a class is active, blue (PD15) pulses once per class index then pauses (1 = still ... 5 = other), so the class reads without a console. The green and orange heartbeat LEDs are untouched.
- **Windowing:** `tools/window.py` cuts one session into 64-sample windows with hop 32, dropping 1 s around every label change and timing gap, and writes one `.npz` per session so whole sessions are assigned to train, validation or test.
- **Regression caught:** `stats` printed no task rows once the label task made 9 tasks, because `runstats.c` capped the snapshot at 8. Raised to 10.

## 2026-12-22

- **Bring-up order:** skip the throwaway-board tests T2 to T6 and build the real plug-on perfboard now. T1 (joints) passed and the LSM6DS3 has its header pins soldered. Risk accepted: a bad IMU or wiring mistake is found after the real board is built. Mitigation: confirm the IMU answers WHO_AM_I on the breadboard before soldering the real board.
