# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is an Arduino-based **closed-loop PI flow controller** for water regulation using a GFS401 Hall-effect sensor, a 12V DC pump, and an L298N H-bridge driver. The active firmware is in `src/firmware/`; `ArduinoIDEcontrol-caudal/` is a flat copy kept in sync for Arduino IDE compatibility.

## Build & Flash

**CI (arduino-cli):**
```bash
arduino-cli core install arduino:avr
arduino-cli lib install "LiquidCrystal I2C"
arduino-cli compile --fqbn arduino:avr:uno src/firmware/control-caudal.ino --output-dir build/
arduino-cli upload  --fqbn arduino:avr:uno --port COM<N> build/control-caudal.ino.hex
```

**Arduino IDE:** open `ArduinoIDEcontrol-caudal/control-caudal/control-caudal.ino`, select **Arduino Uno**, install `LiquidCrystal I2C` from the Library Manager, then upload.

**Serial monitor:** 9600 baud. Output line format (every 1 s):
```
FASE:4,SP:3.00,PV:2.85,PVR:3.20,E:0.15,PWM:142,KP:2.00,KI:0.50,BTN:1,MOD:0
```

**Data capture:**
```bash
python scripts/python/log_datos.py COM<N> <seconds>   # saves CSV
python scripts/python/graficar_respuesta.py            # plots from CSV
```

## Architecture

### Firmware state machine (`control-caudal.ino`)

Boot sequence → `FASE_DIAGNOSTICO` → `FASE_BTN_OK` → `FASE_CONFIRMAR` → `FASE_CONTROL` (or `FASE_ESPERA` on timeout). The single physical button drives all transitions; each phase has its own `loop_*()` function called from `loop()`.

```
FASE_DIAGNOSTICO  →[button]→  FASE_BTN_OK  →[3 s auto]→  FASE_CONFIRMAR
                                                         →[30 s timeout]→  FASE_ESPERA
                                                         →[button]→        FASE_CONTROL
```

Inside `FASE_CONTROL`, a second press enters `modo_ajuste` (gains tuning via pots, PWM frozen) and a second press applies the new KP/KI and resumes closed-loop.

### PI controller (`PIController.cpp`)

Operates internally in **L/min** (limits `[0, SP_MAX]`), not in PWM units. The main loop scales the PI output to PWM:
```cpp
pwm_out = PWM_ARRANQUE + (int)((pi_out / SP_MAX) * (float)(PWM_MAX - PWM_ARRANQUE));
```
Anti-windup is implemented by clamping the integrator:
```cpp
_integral = clamp(_integral, _out_min - _kp * error, _out_max - _kp * error);
```
The integral resets whenever the setpoint changes by more than 0.05 L/min.

### Key constants (`config.h`)

| Constant | Default | Notes |
|---|---|---|
| `TS` | 0.5 s | Sampling period — also scales the pulse counter formula |
| `PULSOS_POR_LITRO` | 5880 | GFS401 factor K |
| `PWM_ARRANQUE` | 60 | Dead-band compensation — measure empirically |
| `ALPHA_FILTRO` | 0.3 | Low-pass EMA weight on flow measurement |
| `KP` / `KI` | 2.0 / 0.5 | Initial gains; tunable in-field via pots on A1/A2 |
| `KP_MIN–MAX` | 0.1–10.0 | Range mapped to pot A1 |
| `KI_MIN–MAX` | 0.0–5.0 | Range mapped to pot A2 |

### Flow calculation

```cpp
Q (L/min) = (pulses_in_Ts * 60) / (PULSOS_POR_LITRO * TS)
```
`TS` must appear in the denominator — omitting it caused a 10× underread bug (fixed in v2.0).

## Versioning Policy

- `src/firmware/` always holds the **active** version being run on the hardware.
- Past versions are frozen in `src/versions/vX.Y/` and mirrored under `ArduinoIDEcontrol-caudal/vX.Y/`. Never overwrite a closed version.
- Each version directory contains a `VERSION.md` with change notes, parameters, and open issues.
- When promoting firmware to a new version: copy current `src/firmware/` into `src/versions/vX.Y/` and `ArduinoIDEcontrol-caudal/vX.Y/control-caudal/`, then edit both copies.

## Dual-Source Sync Rule

Any change to `src/firmware/` must be replicated in `ArduinoIDEcontrol-caudal/control-caudal/` (the flat Arduino IDE copy). The two trees must stay identical.

## Session Log

Development history, design decisions, and detected bugs are recorded in `sesiones/sesiones.md`. Consult it before making structural changes — it contains root-cause analyses for past bugs (scaling, TS in denominator, dead-band).
