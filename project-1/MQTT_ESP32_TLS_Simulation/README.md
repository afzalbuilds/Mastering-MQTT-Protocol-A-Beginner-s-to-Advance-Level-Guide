# Project 1 with TLS in the simulator

You need no board and no account. The ESP32, the sensor and the Wi-Fi are simulated, the broker is real.

1. Open https://wokwi.com/projects/new/esp32
2. Paste `sketch.ino` and `diagram.json` into the tabs with the same names. The sensor and the wires appear.
3. Click the small arrow behind the tabs, then New file. Make `settings.h` and `ca_cert.h`, and paste the two files.
4. In `settings.h`, write your own name into the topic. The broker is public: everybody can read it, so never send a password or private values.
5. Open the Library Manager tab and add `PubSubClient3` and `DHT sensor library`.
6. Press the green button. The program is compiled first, so wait a little.

See the values in your own terminal:

```
mosquitto_sub -h test.mosquitto.org -p 8886 --tls-use-os-certs -t "mqtt-course/YOUR-NAME/#" -v
```

Click on the sensor to change the temperature.

**See a refused certificate:** change `BROKER_PORT` to 8883 and start again. This port has a certificate from another CA.

**It says failed, code -2, or it connects again and again:** look at the speed at the top right. Keep this browser tab in front. In a hidden tab the simulation is very slow, and the broker stops waiting. The public broker can also be busy or down for a while.

**The dots after Getting the time do not stop:** press the green button again. The answer of the time server was lost on its way.

**Your own broker:** the free simulator cannot reach it. Use `MQTT_WeMos_TLS` with a real D1 mini or ESP32.
