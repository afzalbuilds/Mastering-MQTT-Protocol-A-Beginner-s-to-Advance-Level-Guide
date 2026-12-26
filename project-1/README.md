# Project 1: sensor to web page

- `MQTT_WeMos/` Arduino sketch for a D1 mini (ESP8266) or an ESP32 board
- `MQTT_WeMos_TLS/` the same sketch with an encrypted connection (port 8883). Paste your own `ca.crt` into `ca_cert.h`
- `MQTT_ESP32_TLS_Simulation/` the encrypted version for the free Wokwi simulator, no board needed
- `web/index.html` page that shows the values in a browser

## Before you start

- A Mosquitto broker with a normal listener on port 1883 and a WebSocket listener on port 9000 (Section 5), and a password file (Section 6).
- The broker must accept the board. In its configuration file, write `listener 1883` and `listener 9000` without `127.0.0.1` behind them, and restart the broker. Otherwise only programs on the broker's own computer can connect, and the board prints `failed, code -2`. If this computer has a firewall, let both ports in from your home network. Never forward them in your router.

  | | Windows | Mac | Linux |
  | --- | --- | --- | --- |
  | Firewall | the command below, in PowerShell as administrator | click Allow when your Mac asks | `sudo ufw allow 1883/tcp` and `sudo ufw allow 9000/tcp`, if you use ufw |
  | Address of the broker's computer | `ipconfig`, look for IPv4 Address | `ipconfig getifaddr en0` (or `en1`) | `hostname -I` |

  ```
  New-NetFirewallRule -DisplayName Mosquitto -Protocol TCP -LocalPort 1883,9000 -RemoteAddress LocalSubnet
  ```

- Write this address into `secrets.h`. `localhost` does not work there, because for the board that is the board itself.
- Two users: one for the board, and one for the web page that may only read `/afzal-home/room/temperature`. Everybody who opens the page can see its password.
- Rules for both users, if your broker has an ACL file (Section 6). Without a rule, the broker drops the messages and shows no error.

  ```
  user YOUR_MQTT_USER
  topic readwrite /afzal-home/#

  user YOUR_WEB_USER
  topic read /afzal-home/room/temperature
  ```

- Parts: D1 mini, DHT11 or DHT22, 10 kΩ resistor, breadboard, wires, a USB cable that carries data.

| Sensor pin | D1 mini | ESP32 board |
| --- | --- | --- |
| 1 power | 3V3 | 3V3 |
| 2 data, with 10 kΩ to power | D1 (GPIO 5) | GPIO 4 |
| 3 | not used | not used |
| 4 ground | G | GND |

A sensor on a small board with three pins usually has the resistor already. Check the print next to its pins, because the order can differ.

## Run it

1. Arduino IDE 2: add the board package (esp8266 or esp32) in the Boards Manager. For the D1 mini choose **LOLIN(WEMOS) D1 R2 & mini**.
2. Library Manager: install **PubSubClient3** and **DHT sensor library** by Adafruit, with its dependencies. Remove the old PubSubClient first. Both have the same file name and the IDE may pick the wrong one.
3. Fill in `secrets.h`, choose DHT11 or DHT22 in the sketch, upload, open the Serial Monitor at 115200 baud.
4. Fill in the settings at the top of the script in `web/index.html` and open the file in a browser.

Never upload `secrets.h` or the page with real values to GitHub.

## What changed from the first version

Sketch
- Wi-Fi and broker settings are in `secrets.h`, so you can share the sketch without your passwords.
- A value every 5 seconds. The first version waited about 35 seconds and then called `client.loop()` once, so the broker closed the connection each time (keep alive is 15 seconds).
- A failed reading is skipped. Before, it was published as 0.
- Works on ESP8266 and ESP32. Before, it did not compile for an ESP32.
- PubSubClient3 instead of PubSubClient, which is no longer maintained.
- Unused variables and the sensor example text removed.

Web page
- MQTT.js 5 instead of Paho JavaScript, which had its last release in 2018.
- Shows if it is connected and how old the value is, connects again by itself, and ignores messages that are not JSON.
- Random client ID that does not repeat. Before, it was a number from 0 to 99, so two visitors could push each other off the broker.
- Bootstrap 5 without jQuery.

The topic and the message `{"Temp":24.5,"Hum":48.0}` are the same as before, so Project 2 still works. The slash at the start of the topic is allowed but not needed. Leave it out in new projects.

## Tested on 23 December 2026

- The sketch compiles for the D1 mini (core 3.1.2) and the ESP32 (core 3.3.7) with PubSubClient 2.8 and DHT sensor library 1.4.6.
- The sketch logic ran on a computer, with stand-ins for the board and the sensor, against Mosquitto 2.1.2: timing, wrong password, sensor failure, broker restart, LED command.
- The page ran in Chrome against the same broker: login, live value, kept value, wrong password, wrong port.
- The listener lines: with `127.0.0.1`, the broker refused connections to the computer's network address on both ports. Without it, both ports worked, and only with a login.

The TLS connection was tested with a simulated ESP32 and PubSubClient3, not with a D1 mini.

Not tested: a real board or sensor, ESP32 core 4, and the firewall commands for Windows and Linux. `MQTT_WeMos` sends the password without encryption, so use it on your own network only.
