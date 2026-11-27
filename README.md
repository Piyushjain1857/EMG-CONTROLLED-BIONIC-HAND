# EMG-Controlled Bionic Hand

A muscle-signal controlled robotic hand using Arduino Uno, MyoWare EMG sensing and digital logic principles. Developed as a Digital Electronics capstone project at K.R. Mangalam University.

## Project details

| Field      | Details                  |
| ---------- | ------------------------ |
| University | K.R. Mangalam University |
| Programme  | B.Tech CSE (AI & ML)     |
| Section    | B                        |
| Mentor     | Dr Neeraj Pathak         |
| Submission | 27 November 2026         |

### Team members

- Piyush Jain
- Guhika Saha
- Abhay Kumar Gupta
- Sakham Khandelwal
- Aayush Kumar Singh

## Overview

The project explores a low-cost, tendon-driven five-finger hand that opens and closes in response to forearm muscle activity. An EMG sensor conditions the muscle signal, and an Arduino Uno converts it into digital readings. The firmware smooths the readings, compares them with calibrated thresholds and controls three MG90S servo motors. Tendons pull the fingers closed and elastic elements help return them to the open position.

This is an educational prototype, not a clinically validated prosthetic device.

## Features

- Automatic relaxed-muscle baseline calibration at startup
- Exponential moving average (EMA) filtering
- Separate flex and release thresholds (hysteresis)
- Smooth, gradual movement of three servo motors
- Serial monitoring of EMG readings, baseline and hand state
- Software-based binary control demonstrating digital electronics concepts

## Hardware and estimated budget

| Component                                 | Quantity | Estimated cost (INR) |
| ----------------------------------------- | -------: | -------------------: |
| Arduino Uno / Nano (firmware target: Uno) |        1 |                  600 |
| EMG muscle sensor module (MyoWare)        |        1 |                1,500 |
| Disposable skin electrodes                |   1 pack |                  300 |
| MG90S servo motors                        |        3 |                  750 |
| Hand frame                                |    1 set |                  600 |
| Fishing line, elastic, screws and glue    |    1 set |                  250 |
| 6 V supply and buck converter             |        1 |                  300 |
| Breadboard, wires and arm strap           |    1 set |                  200 |
| **Total**                                 |          |            **4,500** |

The budget is the updated estimate from the project report, not verified purchase expenditure.

## System block diagram

```mermaid
flowchart TD
    A[Forearm muscle activity] --> B[Surface electrodes and EMG sensor]
    B --> C[Arduino Uno analog input A3]
    C --> D[10-bit ADC and EMA filtering]
    D --> E[Calibrated threshold decision]
    E --> F[Open or close state]
    F --> G[Servo 1 - D3]
    F --> H[Servo 2 - D5]
    F --> I[Servo 3 - D6]
    G --> J[Tendon-driven hand]
    H --> J
    I --> J
```

## Wiring

| Component           | Connection                                                                         |
| ------------------- | ---------------------------------------------------------------------------------- |
| EMG output          | Arduino A3                                                                         |
| EMG VCC             | 3.3 V as specified in the report; verify compatibility with the exact sensor model |
| EMG GND             | Arduino GND                                                                        |
| Servo 1 signal      | D3                                                                                 |
| Servo 2 signal      | D5                                                                                 |
| Servo 3 signal      | D6                                                                                 |
| All servo VCC wires | Separate regulated 5 V supply sized for combined servo current                     |
| All servo GND wires | External supply GND, with common reference to Arduino GND                          |

**Safety:** Do not power the three servos from the Arduino 5 V pin. Test on the bench with simulated sensor input and tendons disconnected first. Never attach body electrodes while the circuit is connected to a non-isolated USB, charger or mains-powered supply. Use a suitable battery-powered or appropriately medically isolated setup and qualified supervision. Keep fingers clear of moving mechanisms; the firmware does not implement a hardware emergency stop or force limiting.

## How it works

1. At startup, the servos move to their configured open angles.
2. After a one-second delay, the Arduino collects relaxed EMG readings for three seconds and calculates their average as the baseline.
3. The Arduino reads A3 and applies an exponential moving average: `filtered = 0.12 * raw + 0.88 * previous`.
4. If the hand is open and the filtered reading exceeds `baseline + 90`, the controller switches to the closed state.
5. If the hand is closed and the reading falls below `baseline + 45`, it switches back to the open state.
6. Between the thresholds, the previous state is retained to reduce rapid switching.
7. Each servo moves one degree toward its target every 20 ms. The serial monitor reports the state every 200 ms.

## Firmware configuration

| Setting               | Value            |
| --------------------- | ---------------- |
| EMG input             | A3               |
| Servo count           | 3                |
| Servo pins            | 3, 5, 6          |
| Open angles           | 20°, 20°, 20°    |
| Closed angles         | 100°, 100°, 100° |
| Filter alpha          | 0.12             |
| Flex margin           | 90 ADC counts    |
| Release margin        | 45 ADC counts    |
| Calibration time      | 3000 ms          |
| Servo update interval | 20 ms            |
| Serial print interval | 200 ms           |
| Serial baud rate      | 9600             |

These are starting values from the supplied code, not experimentally validated settings. Adjust angles within safe mechanical limits. The ideal commanded travel time for 80 degrees is about 1.6 seconds; actual movement depends on the hardware.

## Digital electronics concepts

The Uno uses a 10-bit ADC to convert the analog signal into readings from 0 to 1023 with the default reference. Threshold comparison creates a binary open/close state. The report represents the decision using `CLOSE = E AND F` and `OPEN = E AND NOT F`, where E is enable and F is the flexion state.

| E   | F   | CLOSE | OPEN |
| --- | --- | ----- | ---- |
| 0   | 0   | 0     | 0    |
| 0   | 1   | 0     | 0    |
| 1   | 0   | 0     | 1    |
| 1   | 1   | 1     | 0    |

These are conceptual logic expressions, not separate physical logic-gate ICs. In the firmware, `emgReady` gates loop execution after calibration, while `handClosed` stores the hysteresis state. The Servo library generates timed servo control pulses rather than ordinary `analogWrite()` outputs.

## Source code structure

| Function         | Purpose                                                                  |
| ---------------- | ------------------------------------------------------------------------ |
| `setup()`        | Initializes serial communication, attaches servos and starts calibration |
| `calibrateEMG()` | Calculates the relaxed baseline                                          |
| `readEMG()`      | Reads and filters the sensor signal                                      |
| `detectMuscle()` | Applies hysteresis and updates the hand state                            |
| `updateServos()` | Moves servos gradually using `millis()` timing                           |
| `printStatus()`  | Prints EMG readings and hand state                                       |
| `loop()`         | Repeats sensing, decision-making and movement                            |

## Software requirements and setup

- Arduino Uno
- Arduino IDE or PlatformIO IDE in VS Code / Antigravity
- Arduino Servo library
- USB cable for programming (electrodes disconnected)

### Option 1: PlatformIO

Repository layout:

```text
EMG-CONTROLLED BIONIC HAND/
├── .gitignore
├── Demo.mp4
├── FINAL_PROJ_REPORT_1_with_video.pdf
├── LICENSE
├── README.md
├── main.cpp
└── platformio.ini
```

`platformio.ini` is configured to compile the single-file firmware directly from the repository root (`src_dir = .`):

```ini
[platformio]
src_dir = .

[env:uno]
platform = atmelavr
board = uno
framework = arduino
monitor_speed = 9600
lib_deps =
    arduino-libraries/Servo@^1.2.2
```

[main.cpp](main.cpp) already includes `<Arduino.h>`, `<Servo.h>`, and the required forward declarations (`calibrateEMG()`, `readEMG()`, `detectMuscle()`, `updateServos()`, and `printStatus()`).

Open the project root in VS Code / Antigravity with PlatformIO installed and run:

```bash
pio run
pio run -t upload
pio device monitor
```

To regenerate the clangd compilation database (`compile_commands.json`) locally for editor IntelliSense:

```bash
pio run -t compiledb
```

Upload only after verifying the board, wiring and safe bench setup.

### Option 2: Arduino IDE

1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. Create a sketch named `EMG_Bionic_Hand` and copy the contents of [main.cpp](main.cpp) into `EMG_Bionic_Hand.ino`.
3. Install **Servo by Arduino** using Library Manager.
4. Select Arduino Uno and the correct port.
5. Verify and upload the sketch with electrodes disconnected.
6. Open Serial Monitor at 9600 baud for bench testing.

## Expected serial output

Illustrative output only (actual baseline and EMG values vary):

```text
EMG CONTROLLED BIONIC ARM
Calibrating EMG...
Keep muscle relaxed!
Baseline EMG: 100.00
Flex Threshold: 190.00
Release Threshold: 145.00
System Ready!
EMG: 105.00 | Baseline: 100.00 | Hand: OPEN
Muscle Flexed -> Closing
EMG: 220.00 | Baseline: 100.00 | Hand: CLOSED
Muscle Relaxed -> Opening
```

## Testing and troubleshooting

| Test                  | Expected behavior                           | Recorded result |
| --------------------- | ------------------------------------------- | --------------- |
| Relaxed input         | Hand remains open                           | Not supplied    |
| Flexion input         | Servos move toward closed angles            | Not supplied    |
| Release input         | Servos return toward open angles            | Not supplied    |
| Repeated flex/release | Consistent response without unwanted jitter | Not supplied    |

| Problem                     | Suggested check                                                                           |
| --------------------------- | ----------------------------------------------------------------------------------------- |
| `Servo.h` not found         | Install Servo and configure the Arduino framework; do not use a normal desktop C compiler |
| `calibrateEMG` not declared | Add the forward declarations for a `.cpp` build                                           |
| Noisy EMG readings          | Check sensor connections and signal quality; recalibrate                                  |
| Servo jitter or resets      | Check regulated supply capacity and common ground                                         |
| Weak grip                   | Check tendon friction, alignment and frame weight                                         |
| No state change             | Check the baseline and margins against measured input; verify the sensor output mode      |

The firmware compiles cleanly with PlatformIO for the Arduino Uno target (6,166 bytes Flash / 19.1%, 539 bytes RAM / 26.3%). Hardware bench testing was not performed during build setup, and the report leaves its experimental observation table blank; no measured performance results are claimed here.

## Limitations and future scope

- EMG readings depend on electrode placement, skin contact and individual muscle activity.
- The current firmware supports only open/close control, not proportional grip or independent finger gestures.
- Grip strength is limited by servo torque and mechanical friction.
- Future improvements could include multiple EMG channels, AI/ML gesture classification, proportional grip control, lighter construction and independent finger actuation.

## Project report and demonstration

- **Project Report:** [FINAL_PROJ_REPORT_1_with_video.pdf](FINAL_PROJ_REPORT_1_with_video.pdf)
- **Demonstration Video:** [Demo.mp4](Demo.mp4)

The report contains the system block diagram and wiring summary on page 6 and an embedded prototype demonstration on page 7 (also included directly in the repository as `Demo.mp4`). Open the PDF in Adobe Acrobat to play the embedded video if needed, as GitHub's PDF preview may not play embedded media.

## Acknowledgment

We thank our mentor, Dr Neeraj Pathak, and the faculty of K.R. Mangalam University for their guidance and support during this Digital Electronics capstone project.

## License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.

## Documentation notes

This README follows the updated three-servo wiring and INR 4,500 estimate in the report. The supplied firmware uses relaxed-only baseline calibration with fixed margins, rather than the relaxed/flexed average threshold described in part of the report. Firmware behavior is documented according to the actual supplied code.
