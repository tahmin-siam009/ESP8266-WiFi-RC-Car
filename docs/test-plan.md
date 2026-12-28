# Verification checklist

This is a proposed test plan, not a record of completed tests. Test in a clear area with a suitable power switch and wheels raised initially. Record the result and actual measurements; do not claim unmeasured performance.

| Test | Expected result | Status |
| --- | --- | --- |
| Inspect connections and measure regulator output | All rails, loads and grounds match verified component specifications | Not recorded |
| Start with motor wheels raised | No unintended motion during startup | Not recorded |
| Join Wi-Fi and open controller | Page loads at displayed IP | Owner supplied controller screenshot; repeat test |
| Forward at low speed | Both wheels drive forward | Not recorded |
| Backward at low speed | Both wheels drive backward | Not recorded |
| Left turn | Opposite wheel directions produce left turn | Not recorded |
| Right turn | Opposite wheel directions produce right turn | Not recorded |
| Speed slider | PWM increases as command increases; 0 stops movement | Not recorded |
| Release directional button | Motors stop | Not recorded |
| Press STOP | Motor PWM becomes zero | Not recorded |
| Disconnect Wi-Fi while moving on stand | Software commands stop after timeout (nominal >600 ms since last command) | Not recorded |
| Horn | Buzzer sounds briefly, nominal 300 ms | Not recorded |
| OLED | Displays IP, movement and commanded speed | Owner photo shows lit OLED; repeat test |
| Multiple drive cycles | No resets, excessive heat or loose connections | Not recorded |

## Measurements to add

- Battery pack chemistry, rated and full-charge voltage, capacity, protection
- Buck output voltage measured under load
- Motor rated voltage and current
- Buzzer voltage and current
- Reliable range and runtime (record test conditions)
- Physical stopping distance at low speed (safe test only)
