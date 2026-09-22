#include "HallSensorCapture.hpp"
#include "Arduino.h"
#include "../Utils/Ports.cpp"

HallSensorCapture::HallSensorCapture(int readPort, int newId) {
  id = newId;
  switch (readPort)
  {
  case I1_PORT:
  case I2_PORT:
  case I3_PORT:
  case I4_PORT:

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