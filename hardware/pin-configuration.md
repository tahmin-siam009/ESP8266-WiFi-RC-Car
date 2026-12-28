# Wiring and pin configuration

This wiring map combines the supplied sketch with the project's earlier connection notes. It is a logical connection reference, not a verified physical schematic or PCB layout.

![Signal wiring](signal-wiring.png)

## NodeMCU to L298N

| L298N module terminal | NodeMCU pin | ESP8266 GPIO | Purpose |
| --- | --- | ---: | --- |
| IN1 | D5 | 14 | Right bridge direction A |
| IN2 | D6 | 12 | Right bridge direction B |
| IN3 | D7 | 13 | Left bridge direction A |
| IN4 | D0 | 16 | Left bridge direction B |
| ENA | D8 | 15 | PWM enable for right bridge |
| ENB | D8 | 15 | PWM enable for left bridge |
| GND | GND | — | Common signal reference |

- Join the two enable inputs to D8 only after removing the ENA and ENB jumpers that would otherwise tie them to the module's logic supply.
- OUT1 and OUT2 connect to the two right-motor leads; OUT3 and OUT4 connect to the left-motor leads.
- If both motors are reversed after assembly, the sketch exposes `REVERSE_MOTORS`. If only one motor is reversed, power off and check that motor's lead polarity.

## OLED (SSD1306 128 × 32 I²C)

| OLED | NodeMCU |
| --- | --- |
| VCC | 3V3, subject to the module's rating |
| GND | GND |
| SDA | D2 (GPIO4) |
| SCL | D1 (GPIO5) |

The code initializes I²C via `Wire.begin(D2, D1)` and uses I²C address `0x3C`.

## Active buzzer

The firmware sets D4 (GPIO2) HIGH when idle and LOW during a horn pulse. The earlier proposed direct connection was buzzer positive to 3V3 and negative to D4 **only for a compatible non-inductive 3.3 V active buzzer drawing no more than 5 mA**. The actual buzzer's electrical rating is unverified; if it is unknown or exceeds the GPIO's safe drive capability, do not connect it directly. Use a suitable separately powered transistor/driver circuit designed for the load and ensure the firmware polarity is compatible.

## Power distribution (earlier proposed arrangement, not measured)

The earlier design notes describe a nominal 7.4 V motor supply, with the LM2596S adjusted to 5 V for logic, and a common ground. A 12 V supply was also discussed subsequently, but the supply used in the photographed car and motor voltage rating were not confirmed. Do not substitute a higher voltage or infer the actual wiring from the photographs.

- Verify battery maximum charged voltage and motor voltage/current ratings before selecting the motor supply.
- The earlier topology takes the compatible motor supply to the L298N motor-supply terminal marked 12V/Vs, and into the LM2596S input. The regulated 5 V output was intended for the L298N logic 5V input (5V_EN regulator jumper removed) and the compatible NodeMCU VIN input. Verify each specific module's labels and documentation before doing this; some boards differ.
- Ensure a single shared ground reference for battery, buck converter, driver, NodeMCU and display. Use wiring and connections rated for the motor current.
- With modules disconnected, measure the converter output with a multimeter before connecting any electronics. Do not connect raw motor-supply voltage to NodeMCU 3V3, GPIO or OLED. Avoid simultaneous external VIN and USB power unless the exact board's power circuit supports it.
- Use a matched protected battery pack and an appropriate charger; do not mix unmatched cells or charge unprotected cells casually. Isolate exposed conductors and secure the power wiring.
- With the wheels off the ground, power up and confirm the motor enable remains inactive until a drive command.

## Boot-pin constraints

GPIO15 (D8) must be LOW and GPIO2 (D4) must be HIGH at reset for normal operation. The attached enable/buzzer circuit must not override these boot levels. If the board fails to start, disconnect motor power and check these signals before reconnecting peripherals. See [Espressif boot-mode guidance](https://docs.espressif.com/projects/esptool/en/latest/esp8266/advanced-topics/boot-mode-selection.html).

The L298's motor and logic supplies are distinct. Consult the [L298 datasheet](https://www.st.com/resource/en/datasheet/cd00000240.pdf) and the documentation for your exact L298N board and NodeMCU revision.
