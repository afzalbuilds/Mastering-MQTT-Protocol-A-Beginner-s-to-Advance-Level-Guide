// Settings for the simulation. There is no secret in this file.
#pragma once

#define WIFI_NAME      "Wokwi-GUEST"          // the Wi-Fi of the simulator
#define WIFI_PASSWORD  ""                     // it has no password

#define BROKER_ADDRESS "test.mosquitto.org"   // a public broker for tests
#define BROKER_PORT    8886                   // TLS, certificate from Let's Encrypt

// Everybody can read this broker. Choose your own name, and never send private values.
#define TOPIC          "mqtt-course/YOUR-NAME/room/temperature"
