#include "HallSensorCapture.hpp"
#include <MPU6050_tockn.h>
/*
*** MPU 6050 Pinout ***
https://randomnerdtutorials.com/esp32-mpu-6050-accelerometer-gyroscope-arduino/

- VCC	Power the sensor (3.3V or 5V)
- GND	Common GND
- SCL	SCL pin for I2C communication (GPIO 22)
- SDA	SDA pin for I2C communication (GPIO 21)
XDA	Used to interface other I2C sensors with the MPU-6050
XCL	Used to interface other I2C sensors with the MPU-6050
AD0	Use this pin to change the I2C address
INT	Interrupt pin – can be used to indicate that new measurement data is available

*/


int filteredValue = 0;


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
  if (selectedPort == -1) {
    Serial.println("Sensor " + String(id) + " - Invalid port");
    return 0;
  }
  int value = analogRead(selectedPort);
  filteredValue = filteredValue * 0.8 + value * 0.2;
  // Serial.print("S" + String(id) + ": "); Serial.println(" ( " + String(value) + " - " + String(filteredValue) + " )");
  return value;
}

/**
 * @brief Get the Sensor Section. 
 * returns the mapped value of the sensor between 5 different sections. if mapped value is outside of the High value it return -1 for no section reads.
 * @return int 
 */
int HallSensorCapture::GetSensorSection() {
  int value = GetSensorValue();
  // Serial.println("VALUE " + String(id) + "  :   " + String(value));
  if (value >= HIGH_READ_VALUE || value <= LOW_READ_VALUE) {
    return -1;
  }
  int mappedValue = map(value, LOW_READ_VALUE, HIGH_READ_VALUE, 0, 5);
  mappedValue = constrain(mappedValue, 0, 4);
  Serial.println("VALUE " + String(id) + "  :   " + String(mappedValue));
  return mappedValue;
}