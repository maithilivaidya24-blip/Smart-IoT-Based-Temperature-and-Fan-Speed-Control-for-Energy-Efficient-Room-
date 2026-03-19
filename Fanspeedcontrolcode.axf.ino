#include <ESP8266WiFi.h> 
#include "DHT.h"

#define DHTPIN D4
#define DHTTYPE DHT11   // Change to DHT11 if you use that

// Fan relays (only one active at a time)
#define RELAY_LOW  D1 
#define RELAY_MED  D2 
#define RELAY_HIGH D6 

DHT dht(DHTPIN, DHTTYPE);

// Temperature thresholds
float lowTemp = 26.0;   // Fan Low
float medTemp = 30.0;   // Fan Medium
float highTemp = 34.0;  // Fan High

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(RELAY_LOW, OUTPUT);
  pinMode(RELAY_MED, OUTPUT);
  pinMode(RELAY_HIGH, OUTPUT);

  // All OFF initially
  digitalWrite(RELAY_LOW, LOW);
  digitalWrite(RELAY_MED, LOW);
  digitalWrite(RELAY_HIGH, LOW);
}

void setFanSpeed(int level) {
  // 0 = Off, 1 = Low, 2 = Medium, 3 = High
  digitalWrite(RELAY_LOW,  LOW);
  digitalWrite(RELAY_MED,  LOW);
  digitalWrite(RELAY_HIGH, LOW);

  if (level == 1) digitalWrite(RELAY_LOW, HIGH);
  if (level == 2) digitalWrite(RELAY_MED, HIGH);
  if (level == 3) digitalWrite(RELAY_HIGH, HIGH);
}

void loop() {
  float t = dht.readTemperature();

  if (isnan(t)) {
    Serial.println("Failed to read DHT sensor!");
    return;
  }

  Serial.print("Temperature: ");
  Serial.println(t);

  if (t < lowTemp) {
    setFanSpeed(0); // OFF 
    Serial.println("Fan OFF");
  } else if (t >= lowTemp && t < medTemp) {
    setFanSpeed(1); // LOW
    Serial.println("Fan LOW");
  } else if (t >= medTemp && t < highTemp) {
    setFanSpeed(2); // MED
    Serial.println("Fan MEDIUM");
  } else if (t >= highTemp) {
    setFanSpeed(3); // HIGH
    Serial.println("Fan HIGH");
  }

  delay(2000);
} 







