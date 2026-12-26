# Mastering MQTT Protocol: course code

This is the code for my Udemy course [Mastering MQTT Protocol: Beginner to Advanced Level Guide](https://www.udemy.com/course/mastering-mqtt-protocol/). It is the same code that you can download in the lectures.

| Folder | What you build | In the course |
| --- | --- | --- |
| [project-1](project-1) | A D1 mini or an ESP32 reads a temperature sensor and sends the values with MQTT. A web page shows them live. There is also a version with TLS, and one for a free simulator. | Section 7 |
| [project-2](project-2) | A Raspberry Pi switches an LED with MQTT. You control it from a web page, or it switches by itself when the room gets too warm. | Section 8 |
| [project-3](project-3) | Node-RED, InfluxDB and Grafana save your sensor values and show them on a live dashboard. A virtual sensor is included, so you do not need a board. | Section 9 |

## How to use it

1. Click the green **Code** button and choose **Download ZIP**, or clone the repository:

   ```bash
   git clone https://github.com/afzalbuilds/Mastering-MQTT-Protocol-A-Beginner-s-to-Advance-Level-Guide.git
   ```

2. Open the folder of your project and follow the steps in its README.
3. Write your own values into the settings. All addresses, names and passwords here are only placeholders, for example `YOUR_BROKER_ADDRESS`.

Projects 1 and 2 need your own Mosquitto broker. Sections 2 to 6 of the course show how to install it and how to protect it with a password. Project 3 brings its own broker.

You have no board? Start with the [simulator](project-1/MQTT_ESP32_TLS_Simulation) or with [Project 3](project-3).

**Never upload your files to GitHub while your real passwords are in them.**

## Questions

Please ask in the Q&A of the course, so other students can read the answer too. Remove your passwords from the text and the screenshots first.
