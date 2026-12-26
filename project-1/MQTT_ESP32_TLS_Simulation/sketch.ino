// Project 1 with TLS in the Wokwi simulator (wokwi.com, ESP32).
// The TLS part is the same as in MQTT_WeMos_TLS. The simulator has no D1 mini, so we use an ESP32.
//
// Libraries: "PubSubClient3" and "DHT sensor library" (Library Manager)
// Settings:  Wi-Fi, broker and topic are in settings.h, the CA certificate is in ca_cert.h

#include <DHT.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>     // TLS, comes with the board package
#include <time.h>
#include "settings.h"
#include "ca_cert.h"

const int DHT_PIN = 4;
const unsigned long READ_EVERY = 5000;   // time between two readings, in milliseconds

DHT dht(DHT_PIN, DHT22);          // the white sensor
WiFiClientSecure network;         // was: WiFiClient network;
PubSubClient mqtt(network);       // no change
unsigned long lastReading = 0;

void setup() {
  Serial.begin(115200);
  dht.begin();
  connectWiFi();
  setClock();                     // a certificate has dates, so the board must know the time

  network.setCACert(CA_CERT);     // trust only brokers with a certificate from this CA
  mqtt.setServer(BROKER_ADDRESS, BROKER_PORT);   // was: 1883
  mqtt.setKeepAlive(120);         // the simulator can be slower than real time
}

void loop() {
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();                    // keeps the connection alive, so call it all the time

  if (millis() - lastReading >= READ_EVERY) {
    lastReading = millis();
    publishReading();
  }
  delay(10);                      // makes the simulation faster
}

void connectWiFi() {
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected");
}

void setClock() {
  Serial.print("Getting the time");
  configTime(0, 0, "pool.ntp.org", "time.google.com");
  while (time(nullptr) < 1700000000) {   // before the answer, the clock starts in 1970
    delay(500);
    Serial.print(".");
  }
  Serial.println(" done");
}

void connectMqtt() {
  // All simulated boards have the same hardware address, so we take a random name here.
  String clientId = "sim-" + String(esp_random(), HEX);

  while (!mqtt.connected()) {
    Serial.print("Connecting to the broker... ");
    if (mqtt.connect(clientId.c_str())) {        // this port needs no login, your own broker does
      Serial.println("connected");
    } else {
      Serial.print("failed, code ");             // -2 = no connection, or the certificate was refused
      Serial.println(mqtt.state());
      printTlsError();
      delay(5000);
    }
  }
}

// Tells you why the certificate was refused.
void printTlsError() {
  char reason[120] = "";
  int code = network.lastError(reason, sizeof(reason));
  if (code != 0 && code != -1) {       // -1 = the board did not even reach the broker
    Serial.print("TLS: ");
    Serial.println(reason);
  }
}

void publishReading() {
  float temperature = dht.readTemperature();   // in °C
  float humidity = dht.readHumidity();         // in %

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("No answer from the sensor. Check the wires.");
    return;                                    // never publish a wrong value
  }

  char message[48];
  snprintf(message, sizeof(message), "{\"Temp\":%.1f,\"Hum\":%.1f}", temperature, humidity);

  bool sent = mqtt.publish(TOPIC, message);
  Serial.println(sent ? message : "Publish failed");
}
