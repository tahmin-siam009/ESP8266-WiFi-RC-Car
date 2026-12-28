# Firmware and protocol

## Core behavior

- C++ Arduino sketch with embedded HTML, CSS and JavaScript.
- ESP8266 is configured in `WIFI_AP` mode; HTTP server listens on port 80.
- I²C display: 128 × 32 SSD1306, address 0x3C.
- Motor enable PWM: range 0–255, frequency 1,000 Hz. Both bridge enable pins share D8.
- `REVERSE_MOTORS = true` in the uploaded sketch to compensate for the prototype's motor polarity configuration.
- The browser begins with a 50% slider setting; the firmware itself begins stopped at 0% commanded speed.
- Direction updates disable PWM and set direction outputs low before setting the next direction.
- Drive timeout: motor stop after more than 600 ms without a drive update, as processed by the main loop.
- Horn output goes low for approximately 300 ms, as processed by the main loop.

## HTTP endpoints

| Method | Path | Parameters | Response |
| --- | --- | --- | --- |
| GET | / | — | HTML controller |
| POST | /drive | d=F/B/L/R/S; s=0..100 | 200 OK; 400 for invalid direction or missing speed |
| POST | /horn | — | 200 OK |

Direction letters: F forward; B backward; L left; R right; S stopped. The server constrains converted speed to 0–100, and treats zero speed as stop. Its numeric parser is permissive, not strict validation.

## Command flow

```mermaid
flowchart TD
    A[Power on] --> B[Initialize motors, OLED and buzzer]
    B --> C{Start Wi-Fi access point}
    C -->|Success| D[Start HTTP server]
    C -->|Failure| E[Report AP failure; motors remain off]
    D --> F[Process requests and timeouts]
    F --> G{New drive request?}
    G -->|Valid| H[Update direction and PWM]
    G -->|Invalid| I[Stop and return HTTP 400]
    G -->|None| J[Check time since last drive update]
    H --> K[Refresh OLED when drive state changes]
    I --> J
    K --> J
    J -->|More than 600 ms while moving| L[Set stop and zero PWM]
    J -->|Otherwise| M[Check horn timer]
    L --> M
    M --> F
```

## Browser controls

The interface sends repeated drive updates approximately every 150 ms while moving or while a stop is awaiting acknowledgement. It sends stop on pointer release, cancellation, lost pointer capture, window blur or tab hide. HTTP requests use a 400 ms browser abort timer; these are intended timings, not measured latency guarantees. The horn button sends a separate request.

## Known limitations

- PWM percentage is the commanded duty cycle; motor RPM and vehicle speed depend on load, gearing, supply and driver losses.
- Shared PWM prevents independent wheel speed control.
- The interface shows the requested motion following a successful HTTP response, not independently sensed motion.
- There is no request-level authentication, multi-client arbitration or hardware emergency stop.
- If OLED initialization fails, the firmware continues without display feedback.
- Network timeout protection requires the microcontroller and firmware to be functioning.

The firmware file is the owner's original supplied sketch and is included unchanged.
