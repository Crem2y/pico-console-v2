# Pico Console V2

![Front view](doc/front.jpg)

[![Version](https://img.shields.io/github/v/release/Crem2y/pico-console-v2?label=version&logo=github&color=blue)](https://github.com/Crem2y/pico-console-v2/releases/latest)
[![Build test](https://github.com/Crem2y/pico-console-v2/actions/workflows/build_test.yml/badge.svg)](https://github.com/Crem2y/pico-console-v2/actions/workflows/build_test.yml)

[Showcase (YouTube)](https://youtu.be/UDwyUTwtObc)

A custom-built handheld console platform based on a multi-MCU architecture.

The system is built around two RP2350 microcontrollers:
one acting as the main processor and the other as a dedicated southbridge.

This project focuses on scalable embedded system design, including multi-processor coordination, custom protocols, and full-stack bare-metal development.

For the previous version of this project, see [pico-console](https://github.com/Crem2y/pico-console).

## Hardware Architecture

![hw_diagram](doc/diagram-HW.drawio.png)

The system consists of two RP2350 microcontrollers.
The RP2350A acts as the main processor, while the RP2350B serves as a
southbridge for input, audio, sensors, haptics, and other peripherals.

For hardware design details, see:
- [rp2350a_main_board](https://github.com/Crem2y/rp2350a_main_board)
- [pico-console-v2-pcb](https://github.com/Crem2y/pico-console-v2-pcb)

## Firmware Architecture

**Logical Architecture**
![sw_diagram](doc/diagram-SW.drawio.png)

**Actual Architecture**
![sw_diagram2](doc/diagram-SW2.drawio.png)

The firmware is organized into application, middleware, and driver layers.
Hardware-specific implementations are isolated in the driver layer, while middleware provides higher-level interfaces for system features such as graphics, input, audio, sensors, and power management.
This separation minimizes hardware dependencies in application code and allows individual hardware implementations to be changed without propagating those changes throughout the software stack.

Peripherals handled by the southbridge follow the same layered design. From the main processor's perspective, southbridge functionality is accessed through middleware and the inter-MCU bridge rather than directly depending on the physical peripheral implementation.

### Bridge Protocol

The main processor and southbridge communicate over UART using a lightweight custom protocol.

The bridge uses a small transport abstraction consisting of `readable`, `read`, `writable`, and `write` callbacks, keeping the protocol implementation independent of the underlying communication peripheral. The same bridge implementation is reused for the optional wireless module with a separate transport instance.

The underlying communication library is maintained separately as [Bridge Protocol](https://github.com/Crem2y/bridge-protocol).

## Features

- Graphics:
    - 480x320 18-bit LCD (50MHz SPI protocol over HSTX)

- Audio:
    - Software mixing pipeline (multi-channel)

- Input:
    - 16 buttons (Nintendo-style ABXY layout)
    - 2 joysticks
    - Touchscreen
    - 6-axis IMU

- Memory & Storage:
    - External PSRAM
    - microSD ([carlk3/no-OS-FatFS-SD-SDIO-SPI-RPi-Pico](https://github.com/carlk3/no-OS-FatFS-SD-SDIO-SPI-RPi-Pico))

- Other:
    - Temperature monitoring
    - Battery monitoring and charging control
    - Dual LRA vibration control
    - LED control (blinking, fading, and breathing)
    - IR communication (RAW, NEC)
    - Designed for extensibility (at southbridge)
        - Qwiic/STEMMA QT Compatible connector
        - HSTX connector (0.5mm pitch 10pin FPC connector)
        - Additional GPIO pads
    - USB HID (Powered by TinyUSB)

## Hardware Test Firmware

The default firmware provides an interactive hardware testing and diagnostics environment and serves as a reference implementation for application development on Pico Console V2.

The test application is implemented in [`hw_test_v2.cpp`](pico_console_v2/src/hw_test_v2.cpp).

### Available Tests

| Menu | Description |
|---|---|
| System Info | Hardware and firmware information, build dates, support flags, and bridge connection status |
| Button Test | Visual button state monitoring and long-press detection |
| Joystick Test | Dual-stick visualization with normalized and raw axis values |
| LED Test | Eight LED operation modes, including blinking, fading, and breathing |
| PSRAM Test | PSRAM capacity and configured clock information, internal SRAM and external PSRAM read/write benchmarks |
| LCD Test | Solid-color patterns, randomized text rendering, and rendering performance measurement (FPS) |
| Graphic Test | Hardware-accelerated image scaling, rotation, affine transformation, and textured 3D cube rendering using INTERP |
| Touch Test | Real-time touch coordinates and freehand drawing |
| Audio Test | Music playback, waveform generation, frequency, volume, mixing, and volume/pitch envelope control |
| Vibration Test | Independent frequency and intensity control of both LRA actuators |
| Battery & Power Test | Input and battery voltage, battery level, external power and charger status, fault monitoring, charge enable and current settings |
| Temperature Test | Main MCU, southbridge MCU, and external NTC temperature monitoring |
| IR Communication Test | RAW/NEC reception, raw pulse visualization, and retransmission of received signals |
| IMU Test | Real-time 3-axis accelerometer and 3-axis gyroscope monitoring |
| SD Card Test | Card insertion and mount status, card information, directory browsing, and text file reading |
| USB Test | USB HID keyboard, touch-controlled mouse, and dual-stick gamepad functionality |

LED and PSRAM tests are available depending on the build configuration.

### Menu Controls

- **Up / Down (D-pad or left joystick):** Navigate the menu.
- **A / START:** Open the selected test.
- **SELECT + START:** Return to the main menu.

## Application Variants
- [pico-console-v2-gb](https://github.com/Crem2y/pico-console-v2-gb)
    - Game Boy emulator for pico-console V2.
- [pico-console-v2-midi](https://github.com/Crem2y/pico-console-v2-midi)
    - MIDI player for pico-console V2.

## Requirements
### Hardware
- [rp2350a_main_board](https://github.com/Crem2y/rp2350a_main_board) - `v1.1.0` or later
- [pico-console-v2-pcb](https://github.com/Crem2y/pico-console-v2-pcb) - `v2.0.0` or later
### Firmware
- [pico-console-v2-sb](https://github.com/Crem2y/pico-console-v2-sb) - `v1.0.02` or later

## How to build & upload firmware

1. Install CMake (at least version 3.13), Python 3, and a GCC cross compiler
```bash
sudo apt install cmake python3 build-essential gcc-arm-none-eabi libnewlib-arm-none-eabi libstdc++-arm-none-eabi-newlib
```
2. Clone this repository with submodules:
```bash
git clone --recurse-submodules https://github.com/Crem2y/pico-console-v2.git
```
3. Launch the build script:
```bash
./pico_build.sh
```
4. Press the reset button twice to enter bootloader mode.

5. Upload the generated `.uf2` file to your board.
    - if you already installed [picotool](https://github.com/raspberrypi/picotool), use this.
```bash
./pico_upload.sh
```

6. (Optional) Launch the clean script to remove build artifacts:
```bash
./pico_clean.sh
```

---

## License
- This project is licensed under the MIT License.  
- See [LICENSE](./LICENSE) for details.

### Third-party components
- Thank you to the many open-source contributors.
- See the `third_party_licenses/` directory for full details.
