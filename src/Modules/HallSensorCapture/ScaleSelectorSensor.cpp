#include "ScaleSelectorSensor.hpp"
#include "Arduino.h"

ScaleSelectorSensor::ScaleSelectorSensor(int readPort, int newId): HallSensorCapture(readPort, newId) {}


/**
 * @brief GetSensorValue returns the pure hall sensor value after apply a correction filter.
 * 
 * @return int 
 */

int ScaleSelectorSensor::GetSensorValue() {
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
 * returns the mapped value of the sensor between 3 different sections. if mapped value is outside of the High value it return -1 for no section reads.
 * @return int 
 */

int ScaleSelectorSensor::GetSensorSection() {
  int value = GetSensorValue();
  if (value >= HIGH_READ_VALUE) {
    return 2;
  } else if (value <= LOW_READ_VALUE) {
    return 0;
  }
  return 1;
  // int mappedValue = map(value, LOW_READ_VALUE, HIGH_READ_VALUE, 0, 3);
  // mappedValue = constrain(mappedValue, 0, 2);
  // return mappedValue;
}