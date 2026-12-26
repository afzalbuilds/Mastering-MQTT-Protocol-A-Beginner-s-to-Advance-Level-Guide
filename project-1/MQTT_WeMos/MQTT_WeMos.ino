// Project 1: read a DHT sensor and publish the values with MQTT.
//
// Boards:    WeMos (LOLIN) D1 mini, or an ESP32 development board
// Libraries: "PubSubClient3" and "DHT sensor library" by Adafruit (Library Manager)
// Settings:  Wi-Fi name, broker address and passwords are in the second tab, secrets.h

#include <DHT.h>
#include <PubSubClient.h>
#include "secrets.h"

#if defined(ESP8266)              // D1 mini
  #include <ESP8266WiFi.h>
  const int DHT_PIN = 5;          // GPIO 5 is the pin marked D1
  const int LED_ON = LOW;         // the LED on this board lights up on LOW
#elif defined(ESP32)              // ESP32 boards
  #include <WiFi.h>
  const int DHT_PIN = 4;          // GPIO 4
  const int LED_ON = HIGH;
#else
  #error "Choose an ESP8266 or ESP32 board first."
#endif

#define DHT_TYPE DHT11            // use DHT22 for the white sensor

const int LED_PIN = 2;            // the small LED on the board
const char TOPIC[] = "/afzal-home/room/temperature";
const unsigned long READ_EVERY = 5000;   // time between two readings, in milliseconds

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient network;
PubSubClient mqtt(network);
unsigned long lastReading = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, !LED_ON);

  dht.begin();
  connectWiFi();
  mqtt.setServer(BROKER_ADDRESS, 1883);
  mqtt.setCallback(onMessage);
}

void loop() {
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();                    // keeps the connection alive, so call it all the time

  if (millis() - lastReading >= READ_EVERY) {
    lastReading = millis();
    publishReading();
  }
}

void connectWiFi() {
  Serial.print("Connecting to Wi-Fi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected");
}

void connectMqtt() {
  // Every client needs its own name. The hardware address of the board is unique.
  String clientId = "esp-" + WiFi.macAddress();
  clientId.replace(":", "");

  while (!mqtt.connected()) {
    Serial.print("Connecting to the broker... ");
    if (mqtt.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD)) {
      Serial.println("connected");
      String commands = String(TOPIC) + "/" + clientId + "/in";
      mqtt.subscribe(commands.c_str());
      Serial.println("Subscribed to " + commands);
    } else {
      // -2 = no broker at this address, 4 or 5 = wrong user name or password
      Serial.print("failed, code ");
      Serial.println(mqtt.state());
      delay(5000);
    }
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

  bool sent = mqtt.publish(TOPIC, message, true);   // true = retained
  Serial.println(sent ? message : "Publish failed");
}

// A command for this board: "1" switches the small LED on, anything else switches it off.
void onMessage(char* topic, byte* payload, unsigned int length) {
  bool on = length > 0 && payload[0] == '1';
  digitalWrite(LED_PIN, on ? LED_ON : !LED_ON);
  Serial.println(on ? "LED on" : "LED off");
}
