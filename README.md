# Smart Solar Tracker Using Arduino for Maximum Efficiency

[![Platform: Arduino](https://img.shields.io/badge/Platform-Arduino%20UNO-00979D?logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Build: arduino-cli](https://img.shields.io/badge/Build-arduino--cli-blue)](https://arduino.github.io/arduino-cli/)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

An automated **single-axis Smart Solar Tracker (Sunflower Tracking System)** built with **Arduino Uno**, two **LDR (Light Dependent Resistor) digital sensor modules**, and a **servo motor** to continuously align a solar panel toward the strongest light source for maximum photovoltaic efficiency.

---

## Table of Contents
- [Overview](#overview)
- [Key Features](#key-features)
- [Hardware Requirements](#hardware-requirements)
- [Pinout & Wiring Diagram](#pinout--wiring-diagram)
- [How It Works](#how-it-works)
- [Calibration & Tuning](#calibration--tuning)
- [Build & Upload with Arduino CLI](#build--upload-with-arduino-cli)
- [Serial Monitor Output](#serial-monitor-output)
- [Troubleshooting](#troubleshooting)
- [Project Structure](#project-structure)
- [Keywords & SEO Tags](#keywords--seo-tags)
- [License](#license)

---

## Overview

Fixed solar panels lose significant energy throughout the day because the sun's angle changes continuously. This **Arduino Smart Solar Tracker** solves that problem using a differential light-sensing closed-loop control system: two LDR modules (`D2` and `D3`) flank the solar panel and feed real-time light detection to the Arduino, which drives a servo motor (`D4`) to keep the panel perpendicular to incoming sunlight.

---

## Key Features

- **Real-Time Light Tracking**: Continuously compares Left (`D2`) and Right (`D3`) LDR states to follow the sun or any directional light source.
- **Anti-Jitter Deadband**: Holds the servo steady when both sensors detect equal light (or both are dark), reducing mechanical wear and power consumption.
- **Safe Angle Clamping**: Constrains servo travel between `10°` and `170°` to protect physical mounts and wiring.
- **Configurable Polarity & Direction**: Supports both active-low (`LOW`) and active-high (`HIGH`) LDR modules and reversible servo rotation via `config.h`.
- **Serial Telemetry**: Streams live sensor states and servo angle at `9600` baud for fast debugging and calibration.
- **Arduino CLI Ready**: Includes `sketch.yaml` and a `Makefile` for one-command compiling, uploading, and serial monitoring.

---

## Hardware Requirements

| Quantity | Component | Notes |
| --- | --- | --- |
| 1 | **Arduino Uno** (or compatible AVR board) | ATmega328P |
| 2 | **Digital LDR Light Sensor Modules** (LM393) | With `VCC`, `GND`, `DO` pins |
| 1 | **Servo Motor** (SG90 / MG90S / MG996R) | `D4` signal control |
| 1 | **Solar Panel Mount / Bracket** | Single-axis tilt/pan mount |
| — | **Jumper Wires & Breadboard** | Male-to-female / male-to-male |
| 1 *(optional)* | **External 5V Power Supply** | Recommended for high-torque servos (share `GND` with Arduino) |

---

## Pinout & Wiring Diagram

| Component | Arduino Pin | Description |
| --- | --- | --- |
| Left LDR Module (`DO`) | `D2` | Digital light input (Left) |
| Right LDR Module (`DO`) | `D3` | Digital light input (Right) |
| Servo Motor (`Signal`) | `D4` | Servo PWM control |
| Modules & Servo `VCC` | `5V` | Use external 5V for heavy servos |
| Modules & Servo `GND` | `GND` | Common ground |

```text
                 +-------------------+
                 |    Arduino UNO    |
                 |                   |
Left LDR (DO) -->| D2                |
Right LDR (DO)-->| D3                |
Servo (Signal)<--| D4                |
                 |               5V  |---> LDR VCC / Servo VCC*
                 |               GND |---> LDR GND / Servo GND
                 +-------------------+
* Note: Disconnect Servo 5V during USB sketch upload if it causes power brownouts.
```

---

## How It Works

1. **Initialization (`setup`)**:
   - Configures `D2` and `D3` as digital inputs (`INPUT`).
   - Attaches the servo on `D4` and centers it at `90°` (`SERVO_START_POS`).
2. **Differential Tracking (`loop`)**:
   - Reads `digitalRead(LDR_LEFT_PIN)` and `digitalRead(LDR_RIGHT_PIN)`.
   - **Left lit, Right dark**: Rotates servo toward Left by `STEP_ANGLE` (`2°`).
   - **Right lit, Left dark**: Rotates servo toward Right by `STEP_ANGLE` (`2°`).
   - **Both lit or both dark**: Holds current angle to avoid oscillation and save energy.
3. **Telemetry**:
   - Prints `Left(D2)`, `Right(D3)`, and `Servo(D4)` angle to the Serial Monitor every `50 ms`.

---

## Calibration & Tuning

All tunable parameters live in [`config.h`](config.h):

- **LDR Sensitivity**: Turn the onboard blue potentiometer on each LM393 LDR module until its indicator LED turns on only under direct light.
- **Sensor Polarity (`LDR_LIGHT_DETECTED`)**: Most LM393 modules output `LOW` when bright light is detected. Change to `HIGH` if your module is active-high.
- **Servo Direction (`DIRECTION_SIGN`)**: If the panel turns *away* from the light, set `DIRECTION_SIGN` to `-1` (or swap the `D2` and `D3` wires).
- **Speed & Smoothness**: Adjust `STEP_ANGLE` (default `2°`) and `LOOP_DELAY_MS` (default `50 ms`).

---

## Build & Upload with Arduino CLI

1. **Check connected board and USB port**:
   ```bash
   arduino-cli board list
   ```
2. **Compile the sketch**:
   ```bash
   arduino-cli compile --fqbn arduino:avr:uno .
   # Or using Makefile:
   make compile
   ```
3. **Upload to Arduino Uno** (replace `/dev/ttyACM0` if your port differs):
   ```bash
   arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno .
   # Or using Makefile:
   make upload PORT=/dev/ttyACM0
   ```
4. **Open Serial Monitor**:
   ```bash
   arduino-cli monitor -p /dev/ttyACM0 --config baudrate=9600
   # Or using Makefile:
   make monitor PORT=/dev/ttyACM0
   ```

---

## Serial Monitor Output

```text
Smart Solar Tracker initialized
LDR Left: D2 | LDR Right: D3 | Servo: D4
Left(D2): LIGHT | Right(D3): DARK  | Servo(D4): 88 deg
Left(D2): LIGHT | Right(D3): DARK  | Servo(D4): 86 deg
Left(D2): LIGHT | Right(D3): LIGHT | Servo(D4): 86 deg
```

---

## Troubleshooting

- **`ioctl("TIOCMSET"): Protocol error` or `programmer is not responding`**:
  - Disconnect the servo's `5V` wire from the Arduino during USB upload (servos can draw enough current on reset to cause USB brownouts).
  - Unplug and replug the USB cable, try a different USB port/cable, or press the Arduino **RESET** button right as the upload starts.
- **Permission denied on `/dev/ttyACM0`**:
  - Add your user to the `dialout` group: `sudo usermod -aG dialout $USER` and re-login.
- **Servo moves in the wrong direction**:
  - Set `DIRECTION_SIGN` to `-1` in `config.h`.

---

## Project Structure

```text
sunflower-tracking/
├── sunflower-tracking.ino   # Main Arduino sketch (setup, tracking loop, serial telemetry)
├── config.h                 # Pinout (D2, D3, D4) and calibration constants
├── sketch.yaml              # Arduino CLI build profile (arduino:avr:uno + Servo)
├── Makefile                 # Convenience targets for compile, upload, and monitor
├── README.md                # Project documentation and wiring guide
├── LICENSE                  # MIT License
└── .gitignore               # Ignored build artifacts and editor files
```

---

## Keywords & SEO Tags

`smart-solar-tracker` `arduino-solar-tracker` `sunflower-tracking` `solar-panel-tracking-system` `arduino-uno` `ldr-sensor` `servo-motor` `renewable-energy` `clean-energy` `iot-solar-tracker` `arduino-cli` `single-axis-solar-tracker` `maximum-solar-efficiency` `embedded-systems` `diy-arduino-project`

---

## License

This project is licensed under the [MIT License](LICENSE).
