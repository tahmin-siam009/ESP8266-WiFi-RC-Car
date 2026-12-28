# Installation and first drive

## 1. Prepare Arduino IDE

Install Arduino IDE from <https://www.arduino.cc/en/software>.

In Preferences, add the ESP8266 package index:

```text
https://arduino.esp8266.com/stable/package_esp8266com_index.json
```

Open Boards Manager and install **esp8266 by ESP8266 Community**. Choose the exact NodeMCU board; the common profile is **NodeMCU 1.0 (ESP-12E Module)**.

In Library Manager install **Adafruit GFX Library** and **Adafruit SSD1306** and accept their dependencies. ESP8266WiFi, ESP8266WebServer and Wire are provided by the ESP8266 core.

References: [ESP8266 installation](https://arduino-esp8266.readthedocs.io/en/stable/installing.html) and [OLED library installation](https://learn.adafruit.com/monochrome-oled-breakouts/arduino-library-and-examples).

## 2. Configure and upload

1. Open the sketch at [firmware/Wifi_Rc_Car_1/Wifi_Rc_Car_1.ino](../firmware/Wifi_Rc_Car_1/Wifi_Rc_Car_1.ino).
2. For personal use, edit its placeholder `ssid` and `password` variables in a separate local copy. Choose a unique password of at least 8 characters. The firmware creates an access point; these are not home-router credentials.
3. Disconnect battery and motor power. Connect NodeMCU via USB and select its serial port.
4. Click Verify, fix any missing dependencies, then Upload. Actual compilation must be performed in the user's Arduino environment; library versions used for the prototype were not recorded.
5. Open Serial Monitor at 115200 baud. Check the IP address and ensure there is no Wi-Fi AP failure message.

## 3. Check hardware before applying motor power

Use the [pin configuration](../hardware/pin-configuration.md). Measure supply voltages, inspect jumper settings and power ratings, verify grounds, secure connections and position the car on a stable stand with its wheels free.

Do not power motors through a NodeMCU GPIO or its 3.3 V pin.

## 4. Connect and drive

- Join the configured car Wi-Fi network on a smartphone.
- Open the IP displayed by the car. The usual address is `http://192.168.4.1/`.
- If the phone prompts about no internet, stay connected to the local network.
- Start at low speed and briefly test every direction. Releasing a direction button should stop the motors.
- Test the physical power-off procedure before moving onto the floor.
- Run the [test plan](test-plan.md) before higher-speed operation.

The prototype has no separate smartphone app. All controls are delivered by the ESP8266 browser interface.
