#include "TouchSensorCapture.hpp"
#include "Arduino.h"
#include "Modules/Utils/Ports.hpp"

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
 * @brief GetSensorValue returns 1 when the finger is touching the sensor, 0 otherwise.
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
