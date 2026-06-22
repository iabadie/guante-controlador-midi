#include "NoteSelectorSensor.hpp"
#include "Arduino.h"

NoteSelectorSensor::NoteSelectorSensor(int readPort, int newId): HallSensorCapture(readPort, newId) {}


/**
 * @brief GetSensorValue returns the pure hall sensor value after apply a correction filter.
 * 
 * @return int 
 */

int NoteSelectorSensor::GetSensorValue() {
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
 * returns the mapped value of the sensor between 5 different sections. if mapped value is outside of the High value it return -1 for no section reads.
 * @return int 
 */

int NoteSelectorSensor::GetSensorSection() {
  int value = GetSensorValue();
  if (value >= HIGH_READ_VALUE || value <= LOW_READ_VALUE) {
    return -1;
  }
  int mappedValue = map(value, LOW_READ_VALUE, HIGH_READ_VALUE, 0, 5);
  mappedValue = constrain(mappedValue, 0, 4);
  return mappedValue;
}