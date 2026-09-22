#include "TouchSensorCapture.hpp"
#include "Arduino.h"
#include "../Utils/Ports.cpp"

TouchSensorCapture::TouchSensorCapture(int readPort, int newId) {
  id = newId;
  switch (readPort)
  {
  case I1_PORT:
  case I2_PORT:
  case I3_PORT:
  case I4_PORT:
    selectedPort = readPort;
    pinMode(selectedPort, INPUT);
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

int TouchSensorCapture::GetSensorValue() {
  int value = digitalRead(selectedPort);
  if (value == 0) {
    return 0;
  }
  return 1;
}
