# DIY Steering Wheel and Pedals

A graduation project focused on designing and building a custom gaming steering wheel with three pedals. It combines mechanical design, 3D-printed parts, and firmware for Arduino Leonardo and ESP32.

![Steering wheel and pedal assembly](images/cover/IMG_20261215_234235921.jpg)

> **Project status:** the prototype is complete and the firmware is final. Some component specifications and measured results may still need to be added to the documentation.

## Overview

The wheel connects to a computer over USB and acts as a HID controller. A rotary encoder measures wheel rotation, and the three pedals use potentiometers. A DC motor and belt drive provide a return-to-center effect.

In the current implementation, the motor is controlled according to the wheel position. The firmware does not receive Force Feedback commands from a game, so this is not full game-driven FFB. Buttons are not used in the current setup.

## Architecture

```mermaid
flowchart LR
    P["3 pedal potentiometers"] --> TX["ESP32 at pedals"]
    TX -- "ESP-NOW" --> RX["ESP32 in wheel base"]
    RX -- "Serial, 9600 baud" --> LE["Arduino Leonardo"]
    EN["Rotary encoder"] --> LE
    LE -- "USB HID" --> PC["Computer / Windows / ETS2"]
    LE -- "PWM" --> DR["BTS7960B H-bridge"]
    DR --> MO["DC 755 motor"]
    MO --> BELT["Belt drive"]
    BELT --> WH["Wheel shaft and rim"]
```

The ESP32 at the pedals sends throttle, brake, and clutch readings over ESP-NOW. The second ESP32 forwards them to the Leonardo as a comma-separated text line in the order `throttle,brake,clutch`, terminated by a newline. The serial connection between the boards is configured for 9600 baud.

## Electronics

| Part | Component / configuration | Notes |
|---|---|---|
| Main controller | Arduino Leonardo | Acts as a USB HID device |
| Pedal communication | 2× ESP32 | Transmitter at the pedals and receiver in the wheel base |
| Wheel position sensing | GSOT59800 rotary encoder | Listed as 600 PPR in the documentation; verify this specification |
| Pedal sensing | 3 potentiometers | Throttle, brake, and clutch; type and value are unconfirmed |
| Drive | DC 755 motor and BTS7960B H-bridge | External 12 V supply; current requirements need verification |
| Mechanical structure | PVC, wood, steel tube, and 3D-printed parts | Exact dimensions and materials of individual parts are not fully documented |

### Pin assignments in the source code

The table below reflects the current firmware configuration, not a verified final wiring diagram.

| Board | Function | Pins |
|---|---|---|
| Arduino Leonardo | Encoder channels A/B | D2 / D3 |
| Arduino Leonardo | H-bridge control RPWM/LPWM | D6 / D5 |
| ESP32 at the pedals | Throttle, brake, clutch | GPIO 32, 33, 34 |
| ESP32 in the wheel base | Serial RX/TX | GPIO 16, 17 |

The transmitter assigns GPIO 32 to throttle, GPIO 33 to brake, and GPIO 34 to clutch. Before powering the device, verify the wiring, common ground, and supply polarity against the actual assembly.

## Firmware

The firmware is split into separate PlatformIO projects. There is no shared `platformio.ini` at the repository root, so each part must be built separately.

| Path | Purpose | PlatformIO environment |
|---|---|---|
| `src/base (wip)/arduino` | Leonardo firmware: encoder and pedal-data processing, motor control, and USB HID | `leonardo` |
| `src/base (wip)/esp32` | ESP32 receiver: receives ESP-NOW data and forwards it to the Leonardo over serial | `esp32dev` |
| `src/pedals/esp32` | ESP32 transmitter at the pedals: reads potentiometers and sends data over ESP-NOW | `esp32dev` |
| `src/base/arduino` | Alternative Leonardo firmware that reads pedal potentiometers directly | `leonardo` |

`src/base (wip)` contains the firmware configuration corresponding to the documented setup with two ESP32 boards. `src/base/arduino` is a separate alternative; do not combine its firmware or wiring with the setup above without adapting it.

### Requirements

- Visual Studio Code with the PlatformIO extension, or PlatformIO Core CLI
- An Arduino Leonardo and two ESP32 Dev Module boards
- USB cables and any drivers required by the boards

The Leonardo project uses the Arduino framework on the AVR platform and the `mheironimus/Joystick` library (`^2.1.1`). The ESP32 projects use the Arduino framework on the Espressif 32 platform.

### Build and upload

Run these commands from the repository root. Build each firmware project separately:

```sh
pio run -d "src/base (wip)/arduino"
pio run -d "src/base (wip)/esp32"
pio run -d "src/pedals/esp32"
```

After connecting the corresponding board, upload its firmware with:

```sh
pio run -d "src/base (wip)/arduino" -t upload
```

Use the same command for the other projects, changing the path as needed. If PlatformIO does not detect the board automatically, set the correct serial port in the project configuration or select it in the PlatformIO environment.

## Mechanical design and project files

- `stl/volant` — models of steering-wheel components
- `stl/pedaly` — pedal and pedal-mechanism models
- `stl/radici paka` — a model file related to a gear shifter
- `stl/media` — build photos and videos
- `images` — assembly photos, reference images, and the wiring diagram

### Wiring diagram

<div style="position: relative; width: 100%; padding-top: calc(max(56.25%, 400px));">
  <iframe src="https://app.cirkitdesigner.com/project/f1c80817-fc01-414b-a5b8-d68fa57e7eee?view=interactive_preview" style="position: absolute; top: 0; left: 0; width: 100%; height: 100%; border: none;"></iframe>
</div>
<p style="margin-top: 5px;">Edit this project interactively in <a href="https://app.cirkitdesigner.com/project/f1c80817-fc01-414b-a5b8-d68fa57e7eee" target="_blank">Cirkit Designer</a>.</p>

The repository also contains alternative firmware variants. Compare the diagram with the completed assembly before making wiring changes.

## Documentation

Detailed descriptions of the mechanical design, electronics, data flow, and testing are available in the [technical documentation PDF](documentation/documentation.pdf) and its [LaTeX source](documentation/documentation.tex).

Some information has not yet been fully recorded in the documentation, particularly component specifications, mechanical dimensions, pedal calibration, and test results in Windows 11 and Euro Truck Simulator 2.
