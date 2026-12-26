# Project 2: switch an LED on a Raspberry Pi with MQTT

| File | Lecture in Section 8 | What it does |
|---|---|---|
| `Python Code/blink.py` | Working With Raspberry Pi GPIO Pins & LED Blink Example | Blinks the LED, without MQTT |
| `Python Code/mqtt_sub.py` | Raspberry PI Paho-MQTT Subscribe Client To Control LED | Switches the LED when `On` or `Off` arrives |
| `web/index.html` | Raspberry PI Led Control Via Web APP | Shows the readings and has a button for the LED |
| `Python Code/mqtt_pub.py` | M2M Communication Example Using WeMos D1 Mini & Raspberry PI via MQTT | Switches the LED by itself: on at 30 °C or more, off at 29 °C or less |
| `Python Code/settings.py` | Raspberry PI Paho-MQTT Subscribe Client To Control LED | Your broker address, user name and password |

## Wiring

GPIO 18 (physical pin 12) → 330 ohm resistor → long leg of the LED. Short leg → ground (physical pin 6).
The pins work with 3.3 V. Never connect 5 V to a GPIO pin.

## Install

Raspberry Pi OS based on Debian 13 (trixie):

    sudo apt update
    sudo apt install python3-gpiozero python3-paho-mqtt

On the older Bookworm version, apt installs Paho 1.6, which is too old for these programs. Use a virtual environment there:

    python3 -m venv --system-site-packages mqtt-env
    source mqtt-env/bin/activate
    pip install paho-mqtt

## Run

1. Write your own values into `settings.py`. Before you share or upload the project, put the placeholders back.
2. `python3 blink.py` to check the wiring. Stop with Ctrl+C.
3. `python3 mqtt_sub.py`, and leave it running.
4. Write the address of your broker into `web/index.html` and open the page in a browser. It uses the WebSocket port 9000 from Section 5.
5. Start `python3 mqtt_pub.py` in a second terminal.

The Raspberry Pi and the web page must be able to reach your broker. If you skipped project 1, read "Before you start" in its README first: listener lines, firewall and the address of your broker.

If your broker has access rules (Section 6), both users need one. Without a rule, the broker drops the messages and shows no error:

    user YOUR_MQTT_USER
    topic readwrite /afzal-home/#

    user YOUR_WEB_USER
    topic read /afzal-home/room/temperature
    topic write /afzal-home/room/led
    topic read /afzal-home/room/led/state

On the internet, use TLS (port 8883, and `wss://` for the page), never plain MQTT.

## What changed from the 2021 version

- User name and password are in `settings.py` only, and the web page asks for them.
- GPIO Zero instead of `RPi.GPIO`, which does not support the Raspberry Pi 5.
- Paho 2 calls: `CallbackAPIVersion.VERSION2`, `reason_code`, `properties`. A refused login is now reported.
- `mqtt_sub.py`: only `On` and `Off` do something. Before, every other text switched the LED off.
- New topic `/afzal-home/room/led/state` (retained): the Raspberry Pi reports what the LED really does. A last will sets it to `Offline`.
- `mqtt_pub.py`: two limits instead of one, a command only when something changes, broken and stored readings are ignored.
- `index.html`: MQTT.js 5 instead of Paho JavaScript 1.0, no jQuery or Bootstrap, asks for the login, reconnects, marks stored readings, and the button follows the real state.

## Tested on 23 December 2026

- With Mosquitto 2.1.2 on a Mac: both MQTT programs and the web page, with good, unknown, broken and stored messages, a wrong password, a stopped Raspberry Pi program and a broker restart.
- **Not tested:** a real Raspberry Pi and LED, and the real `gpiozero` and `paho-mqtt` packages. For the test, small stand-ins with the documented calls took their place.
- The web page was tested with MQTT.js 5.16.0. It loads 5.18.1.
