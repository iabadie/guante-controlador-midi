#include "HallSensorCapture.hpp"
#include "Arduino.h"

HallSensorCapture::HallSensorCapture(int readPort, int newId) {
  id = newId;
  switch (readPort)
  {
  case HALL_PORT_32:
  case HALL_PORT_33:
  case HALL_PORT_34:
  case HALL_PORT_35:
  case HALL_PORT_36:
    selectedPort = readPort;
    break;
  default:
    break;
  }
}

/**
 * @brief GetSensorValue returns the pure hall sensor value after apply a correction filter.
 * 
 * @return int 
 */

int HallSensorCapture::GetSensorValue() {
  return -1;
}

/**
 * @brief Get the Sensor Section. 
 * returns the mapped value of the sensor between 5 different sections. if mapped value is outside of the High value it return -1 for no section reads.
 * @return int 
 */
int HallSensorCapture::GetSensorSection() {
  return -1;
}