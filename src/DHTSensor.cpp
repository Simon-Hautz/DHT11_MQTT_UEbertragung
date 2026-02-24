#include "DHTSensor.h"
#include <Arduino.h>

#define DHTPIN 25
#define DHTTYPE DHT11

static DHT dht(DHTPIN, DHTTYPE);

void sensorBegin() {
  dht.begin();
}

float readHumidity() {
  return dht.readHumidity();
}

float readTemperature() {
  return dht.readTemperature();
}
