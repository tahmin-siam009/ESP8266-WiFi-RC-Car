#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Motor driver pins
#define IN1 D5
#define IN2 D6
#define IN3 D7
#define IN4 D0
#define EN D8

// Active buzzer
#define BUZZER D4

const bool REVERSE_MOTORS = true;

// OLED display
Adafruit_SSD1306 display(128, 32, &Wire, -1);

// WiFi credentials
const char* ssid = "Name Your Wifi";
const char* password = "Wifi Password";

ESP8266WebServer server(80);

bool oledReady = false;
char motion = 'S';
int speedPercent = 0;

unsigned long lastCommand = 0;
const unsigned long timeoutMs = 600;

// Horn settings
bool hornActive = false;
unsigned long hornStart = 0;
const unsigned long hornDuration = 300;

// Web controller
const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Wi-Fi RC Car</title>

<style>
body {
    font-family: Arial;
    text-align: center;
    background: #101827;
    color: white;
    margin: 0;
    padding: 24px;
    touch-action: manipulation;
}

main {
    max-width: 360px;
    margin: auto;
}

.pad {
    display: grid;
    grid-template-columns: repeat(3, 1fr);
    gap: 10px;
    margin: 24px 0;
}

button {
    min-height: 76px;
    border: 0;
    border-radius: 14px;
    background: #2563eb;
    color: white;
    font-size: 25px;
    font-weight: bold;
    touch-action: none;
    user-select: none;
}

button:active {
    background: #1d4ed8;
}

.stop {
    background: #dc2626;
    font-size: 18px;
}

.horn {
    background: #d97706;
    font-size: 20px;
    width: 100%;
    min-height: 54px;
    margin-top: 18px;
}

input {
    width: 100%;
    accent-color: #3b82f6;
}

#status {
    color: #a7f3d0;
}
</style>
</head>

<body>
<main>

<h1>Wi-Fi RC Car</h1>

<p id="status">Stopped</p>

<div class="pad">

<span></span>
<button data-cmd="F">&#9650;</button>
<span></span>

<button data-cmd="L">&#9664;</button>
<button class="stop" id="stop">STOP</button>
<button data-cmd="R">&#9654;</button>

<span></span>
<button data-cmd="B">&#9660;</button>
<span></span>

</div>

<p>Speed: <span id="value">50</span>%</p>

<input id="speed" type="range"
       min="0" max="100" step="5" value="50">

<button class="horn" id="horn">HORN</button>

<p>Hold a direction button to drive. Release to stop.</p>

</main>

<script>

const slider = document.getElementById('speed');
const status = document.getElementById('status');

const labels = {
    F: 'Forward',
    B: 'Backward',
    L: 'Left',
    R: 'Right',
    S: 'Stopped'
};

let cmd = 'S';
let active = null;
let busy = false;
let lastSent = 'S';

async function send() {

    if (busy) return;

    busy = true;

    const requested = cmd;
    const controller = new AbortController();

    const timer = setTimeout(
        () => controller.abort(), 400
    );

    try {

        const response = await fetch(
            '/drive?d=' + requested +
            '&s=' + slider.value,
            {
                method: 'POST',
                cache: 'no-store',
                signal: controller.signal
            }
        );

        if (!response.ok)
            throw new Error();

        lastSent = requested;
        status.textContent = labels[cmd];

    } catch(e) {

        status.textContent = 'Connection interrupted';

    } finally {

        clearTimeout(timer);
        busy = false;

        if (cmd !== requested)
            send();
    }
}

function stop() {

    cmd = 'S';
    active = null;
    send();
}

document.querySelectorAll('[data-cmd]').forEach(b => {

    b.addEventListener('pointerdown', e => {

        if (active !== null || e.button !== 0)
            return;

        e.preventDefault();

        active = e.pointerId;
        b.setPointerCapture(e.pointerId);

        cmd = b.dataset.cmd;

        send();
    });

    ['pointerup', 'pointercancel', 'lostpointercapture']
    .forEach(type => {

        b.addEventListener(type, e => {

            if (e.pointerId === active)
                stop();
        });
    });

    b.addEventListener('contextmenu',
        e => e.preventDefault());
});

document.getElementById('stop')
    .addEventListener('pointerdown', stop);

document.getElementById('stop')
    .addEventListener('click', stop);

// Horn command
function honk() {

    fetch('/horn', {
        method: 'POST',
        cache: 'no-store'
    }).catch(() => {});
}

document.getElementById('horn')
    .addEventListener('pointerdown', e => {

        e.preventDefault();
        honk();
    });

document.getElementById('horn')
    .addEventListener('click', e => {

        if (e.detail === 0)
            honk();
    });

slider.addEventListener('input', () => {

    document.getElementById('value').textContent =
        slider.value;
});

window.addEventListener('blur', stop);

document.addEventListener('visibilitychange', () => {

    if (document.hidden)
        stop();
});

setInterval(() => {

    if (cmd !== 'S' || lastSent !== 'S')
        send();

}, 150);

</script>
</body>
</html>
)HTML";

// Movement status
const char* movementName() {

    switch (motion) {

        case 'F': return "FORWARD";
        case 'B': return "BACKWARD";
        case 'L': return "LEFT";
        case 'R': return "RIGHT";

        default: return "STOPPED";
    }
}

// OLED display
void showStatus() {

    if (!oledReady)
        return;

    display.clearDisplay();

    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(WiFi.softAPIP());

    display.setTextSize(2);
    display.setCursor(0, 8);
    display.print(movementName());

    display.setTextSize(1);
    display.setCursor(0, 24);
    display.print("Speed: ");
    display.print(speedPercent);
    display.print("%");

    display.display();
}

// Motor control
void setDrive(char direction, int speed) {

    speed = constrain(speed, 0, 100);

    if (direction == 'S' || speed == 0) {

        direction = 'S';
        speed = 0;
    }

    if (direction == motion &&
        speed == speedPercent)
        return;

    if (direction != motion) {

        analogWrite(EN, 0);

        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);

        if (direction != 'S') {

            bool rightForward =
                direction == 'F' || direction == 'L';

            bool leftForward =
                direction == 'F' || direction == 'R';

            // Correct reversed motor directions
            if (REVERSE_MOTORS) {

                rightForward = !rightForward;
                leftForward = !leftForward;
            }

            digitalWrite(IN1, rightForward ? HIGH : LOW);
            digitalWrite(IN2, rightForward ? LOW : HIGH);

            digitalWrite(IN3, leftForward ? HIGH : LOW);
            digitalWrite(IN4, leftForward ? LOW : HIGH);
        }
    }

    motion = direction;
    speedPercent = speed;

    analogWrite(EN, map(speed, 0, 100, 0, 255));

    showStatus();
}

void setup() {

    // Motor initialization
    pinMode(EN, OUTPUT);
    digitalWrite(EN, LOW);

    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

    analogWriteRange(255);
    analogWriteFreq(1000);

    // Buzzer initialization (active LOW)
    digitalWrite(BUZZER, HIGH);
    pinMode(BUZZER, OUTPUT);

    Serial.begin(115200);

    // OLED initialization
    Wire.begin(D2, D1);

    oledReady = display.begin(
        SSD1306_SWITCHCAPVCC, 0x3C
    );

    if (oledReady)
        display.setTextColor(SSD1306_WHITE);

    // Wi-Fi
    WiFi.mode(WIFI_AP);

    if (!WiFi.softAP(ssid, password)) {

        Serial.println("Wi-Fi AP failed");
        return;
    }

    Serial.println(WiFi.softAPIP());

    showStatus();

    // Web controller
    server.on("/", HTTP_GET, []() {

        server.send_P(
            200, PSTR("text/html"), PAGE
        );
    });

    // Motor commands
    server.on("/drive", HTTP_POST, []() {

        String d = server.arg("d");

        if (d.length() != 1 ||
            String("FBLRS").indexOf(d.charAt(0)) < 0 ||
            !server.hasArg("s")) {

            setDrive('S', 0);

            server.send(
                400, "text/plain", "Invalid command"
            );

            return;
        }

        lastCommand = millis();

        setDrive(
            d.charAt(0),
            server.arg("s").toInt()
        );

        server.sendHeader(
            "Cache-Control", "no-store"
        );

        server.send(200, "text/plain", "OK");
    });

    // Horn command
    server.on("/horn", HTTP_POST, []() {

        digitalWrite(BUZZER, LOW);

        hornStart = millis();
        hornActive = true;

        server.sendHeader(
            "Cache-Control", "no-store"
        );

        server.send(200, "text/plain", "OK");
    });

    server.begin();
}

void loop() {

    // Automatic motor stop
    if (motion != 'S' &&
        millis() - lastCommand > timeoutMs) {

        setDrive('S', 0);
    }

    // Automatic horn stop
    if (hornActive &&
        millis() - hornStart >= hornDuration) {

        digitalWrite(BUZZER, HIGH);
        hornActive = false;
    }

    server.handleClient();
}