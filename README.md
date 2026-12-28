
![ESP8266 Wi-Fi RC Car](images/project-banner.jpg)

# ESP8266 Wi-Fi RC Car

A browser-controlled, two-wheel-drive RC car built with a NodeMCU ESP8266, an L298N dual H-bridge, and a compact OLED status display. Drive, steer, adjust the speed, or honk from a smartphone connected directly to the car's Wi-Fi network — no dedicated app or internet connection required.

![Platform: ESP8266](https://img.shields.io/badge/Platform-ESP8266-2563eb)
![Language: Arduino C++](https://img.shields.io/badge/Arduino-C%2B%2B-00979D)
![Control: Wi-Fi](https://img.shields.io/badge/Control-Wi--Fi-0f766e)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

**Designed and built by [Tahmin Mahmud Siam](https://github.com/tahmin-siam009).**

<p align="center">
  <img src="images/top-view.webp" width="310" alt="Top view of the assembled ESP8266 RC car">
  <img src="images/web-controller.webp" width="230" alt="Actual smartphone web controller with direction, speed and horn controls">
</p>

## Contents

- [Features](#features)
- [Hardware](#hardware)
- [System architecture](#system-architecture)
- [Wiring](#wiring)
- [Getting started](#getting-started)
- [How to drive](#how-to-drive)
- [Firmware overview](#firmware-overview)
- [Project gallery](#project-gallery)
- [Testing and limitations](#testing-and-limitations)
- [Future improvements](#future-improvements)

## Features

- **Direct Wi-Fi connection:** the ESP8266 creates its own access point and hosts a responsive browser interface.
- **Directional driving:** forward, reverse, left, right and stop using differential steering.
- **Variable speed:** a 0–100% slider controls shared motor PWM (1 kHz).
- **OLED feedback:** shows the access-point IP address, motion state and commanded speed.
- **Remote horn:** active buzzer with an automatic 300 ms shutoff.
- **Release-to-stop:** the browser sends a stop command when a directional button is released.
- **Command timeout:** the firmware stops the motors if drive updates cease for more than 600 ms. This is a software safeguard, not an emergency-stop system.

## Hardware

| Component | Quantity | Purpose |
| --- | ---: | --- |
| ESP8266 NodeMCU | 1 | Wi-Fi access point, HTTP server and motor control |
| 0.91-inch SSD1306 I²C OLED (128 × 32) | 1 | IP address, direction and speed feedback |
| L298N dual H-bridge module | 1 | Bidirectional motor drive |
| N20 geared DC motor, 300 RPM | 2 | Differential drive |
| LM2596S adjustable step-down converter module (advertised 3 A) | 1 | Regulated logic supply |
| Active buzzer | 1 | Horn |
| LFR chassis/frame | 1 | Mechanical support |
| Ball Caster 3PI N20 | 1 | Passive third support point |
| Wheels, breadboard, jumper wires and mounting hardware | As needed | Assembly |
| Suitable protected battery pack | 1 | Portable supply; confirm voltage and ratings |

See the [bill of materials](hardware/components.md) for details, including the specifications that need checking before replication.

## System architecture

![System architecture showing the smartphone connected to the ESP8266 which controls the motor driver, OLED and buzzer](hardware/system-architecture.png)

The controller serves its webpage locally over HTTP. It translates requests into L298N direction signals and a shared PWM enable signal, while updating the OLED and handling the buzzer.

## Wiring

![Signal connection diagram for the NodeMCU, L298N, OLED and active buzzer](hardware/signal-wiring.png)

| NodeMCU | GPIO | Connection |
| --- | ---: | --- |
| D5 | 14 | L298N IN1 |
| D6 | 12 | L298N IN2 |
| D7 | 13 | L298N IN3 |
| D0 | 16 | L298N IN4 |
| D8 | 15 | L298N ENA and ENB (shared PWM) |
| D2 | 4 | OLED SDA |
| D1 | 5 | OLED SCL |
| D4 | 2 | Horn control, active LOW |

Right motor: OUT1/OUT2. Left motor: OUT3/OUT4.

**Before powering the car:** verify the motor voltage, battery pack, regulator output, logic power connections and jumper configuration against the [full wiring guide](hardware/pin-configuration.md). The signal wiring is supported by the original firmware and earlier wiring notes; the exact physical supply voltage and buzzer rating have not been independently measured. Do not assume that a motor driver's terminal marked “12V” authorizes using a 12 V battery.

## Getting started

1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. Add the [ESP8266 board package](https://arduino-esp8266.readthedocs.io/en/stable/installing.html) through Boards Manager. Use the NodeMCU board profile that matches your hardware (commonly **NodeMCU 1.0 (ESP-12E Module)**).
3. Install **Adafruit GFX Library** and **Adafruit SSD1306** via Library Manager, with their dependencies.
4. Open [Wifi_Rc_Car_1.ino](firmware/Wifi_Rc_Car_1/Wifi_Rc_Car_1.ino).
5. Change the placeholder access-point SSID and password in a local copy. Choose a private password of at least 8 characters and never commit it.
6. Disconnect motor power and upload the sketch over USB. Use the serial monitor at **115200 baud** to read the access-point IP address.
7. Follow the [setup and first-drive guide](docs/installation.md) to verify the hardware with the wheels raised before driving.

## How to drive

1. Switch on the verified car power supply.
2. Join the car's Wi-Fi network on your phone.
3. Open the IP address shown on the OLED or serial monitor. The usual default is `http://192.168.4.1/`.
4. Select a low speed first, hold a directional button to move, and release it to stop.

| Control | Action |
| --- | --- |
| ▲ / ▼ | Drive forward / backward |
| ◀ / ▶ | Turn left / right using opposite wheel directions |
| STOP | Command zero motor PWM |
| Speed slider | Choose the command percentage (0–100%, in 5% steps) |
| HORN | Play a short buzzer signal |

The speed percentage denotes motor PWM demand, **not measured RPM or vehicle speed**.

## Firmware overview

| Function | Purpose |
| --- | --- |
| `setup()` | Initializes the pins, I²C display, PWM, Wi-Fi hotspot and HTTP server |
| `setDrive()` | Sets motor direction and shared speed; disables PWM before a direction change |
| `showStatus()` | Updates OLED motion and speed text |
| `loop()` | Handles HTTP requests and checks motor and horn timeout conditions |

The web interface (HTML, CSS and JavaScript) is embedded directly in the Arduino sketch, so there is no separate web-server deployment.

See [firmware details and endpoints](docs/firmware.md) for the API, control flow and timing.

## Project gallery

<table>
<tr><td align="center"><img src="images/side-view-1.webp" width="330" alt="Side view of the completed RC car"><br>Side view — electronics and chassis</td><td align="center"><img src="images/side-view-2.webp" width="330" alt="Opposite side of the RC car"><br>Opposite side — power and drive assembly</td></tr>
<tr><td align="center"><img src="images/top-view.webp" width="330" alt="Top view of breadboard and modules"><br>Top view — onboard electronics</td><td align="center"><img src="images/bottom-view.webp" width="330" alt="Underside showing gears, wheels and ball caster"><br>Underside — wheels and ball caster</td></tr>
</table>

The photographs and controller screenshot show the actual prototype. A driving demonstration video has not yet been supplied.

## Testing and limitations

The owner supplied the built prototype, original firmware and controller screenshot. This repository package has been reviewed against the supplied code; it has not been newly compiled or hardware-tested by the documentation preparer.

- Shared PWM means independent left/right speed settings are not implemented.
- No measured RPM, range, battery runtime or top speed is claimed.
- There are no wheel encoders or automatic obstacle sensors in this build.
- The local HTTP control endpoints do not have independent request-level authentication; do not expose them to untrusted clients.
- The watchdog is software-based. Use a physical power switch and a clear driving area.

Use the [verification checklist](docs/test-plan.md) to record real results and see [troubleshooting](docs/troubleshooting.md) if an issue arises.

## Future improvements

- Replace breadboard wiring with secured connectors or a dedicated PCB.
- Add a protected, documented battery system and physical power switch.
- Add independent left/right PWM and smooth acceleration.
- Use a more efficient motor driver and closed-loop speed control.
- Add battery telemetry, obstacle detection or a camera if desired.

## Author and license

**Tahmin Mahmud Siam** — [@tahmin-siam009](https://github.com/tahmin-siam009)

The project is released under the [MIT License](LICENSE). Third-party libraries remain subject to their own licenses.

### Technical references

- [ESP8266 Arduino core](https://github.com/esp8266/Arduino)
- [ESP8266 boot-pin guidance](https://docs.espressif.com/projects/esptool/en/latest/esp8266/advanced-topics/boot-mode-selection.html)
- [Adafruit SSD1306 Arduino libraries](https://learn.adafruit.com/monochrome-oled-breakouts/arduino-library-and-examples)
- [STMicroelectronics L298 datasheet](https://www.st.com/resource/en/datasheet/cd00000240.pdf)

## Working Demonstration

![RC Car Demonstration](images/demonstration.gif)
