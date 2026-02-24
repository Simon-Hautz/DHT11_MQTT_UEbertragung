#ifndef DHTSENSOR_H
#define DHTSENSOR_H

#include <DHT.h>

void sensorBegin();
float readHumidity();
float readTemperature();

#endif // DHTSENSOR_H
