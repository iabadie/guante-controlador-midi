#include "SustainSelectorSensor.hpp"
#include "Arduino.h"

SustainSelectorSensor::SustainSelectorSensor(int readPort, int newId): HallSensorCapture(readPort, newId) {}

int SustainSelectorSensor::GetSensorValue() {
  if (selectedPort == -1) {
    Serial.println("Sensor " + String(id) + " - Invalid port");
    return 0;
  }
  int value = analogRead(selectedPort);
  filteredValue = filteredValue * 0.8 + value * 0.2;
  return filteredValue;
}

/**
 * @brief Get the Sensor Section. 
 * returns 1 when sensor is active and 0 when is inactive. Activate gesture is close to the magnet from mid distance between max and min possible value.
 * @return int 
 */

int SustainSelectorSensor::GetSensorSection() {
  int value = GetSensorValue();
  if (value >= HIGH_READ_VALUE || value <= LOW_READ_VALUE) {
    return 0;
  }
  if (value < (LOW_READ_VALUE + (HIGH_READ_VALUE - LOW_READ_VALUE))) {
    return 1;
  }
  return 0;
}
