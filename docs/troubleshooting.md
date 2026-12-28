# Troubleshooting

Disconnect motor power before modifying wiring. Refer to the [pin configuration](../hardware/pin-configuration.md).

| Problem | Checks |
| --- | --- |
| Board will not boot | Make sure D8/GPIO15 remains LOW and D4/GPIO2 HIGH at reset; disconnect loads while testing. Verify regulated supply and correct board profile. |
| Wi-Fi network not visible | Check Serial Monitor at 115200 baud for AP failure; verify SSID, access-point password length and power stability. |
| Controller will not load | Ensure phone is still connected directly to the car, then use the IP from OLED/serial monitor. |
| Motors do not turn | Verify nonzero speed and power/current ratings; check common ground, driver jumper settings and shared D8 connection. |
| Directions reversed | Verify right/left motor output assignment and lead polarity. If both motors are reversed, check `REVERSE_MOTORS`. |
| OLED blank | Check 3.3 V compatibility, ground, D2 SDA, D1 SCL, address 0x3C and installed libraries. |
| Horn silent or board fails to boot | Verify buzzer type, safe current and active-low polarity; do not use unknown or high-current loads directly on GPIO. |
| NodeMCU resets when moving | Stop and inspect regulator capacity, wiring, motor supply, grounding and voltage sag. Do not raise voltage indiscriminately. |
| L298N becomes excessively hot | Stop. Check motor stall current, supply voltage, cooling and driver limits before any further testing. |

Use the [verification checklist](test-plan.md) after repairs.
