#include "HallSensorCapture.hpp"
#include "Arduino.h"
#include "Modules/Utils/Ports.hpp"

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
 * @brief GetSensorValue returns the raw analog Hall sensor reading after applying a smoothing filter.
 *
 * @return int
 */
int HallSensorCapture::GetSensorValue() {
  if (selectedPort == -1) {
    Serial.println("Sensor " + String(id) + " - Invalid port");
    return 0;
  }
  int value = analogRead(selectedPort);
  filteredValue = filteredValue * 0.8 + value * 0.2;
  return filteredValue;
}
