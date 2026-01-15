#include "MotionCapture.hpp"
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


MPU6050 mpu6050(Wire);

MotionCapture::MotionCapture(){}

void MotionCapture::initializeMotionCapture() {
  Serial.println("INITIALIZING MOTION CAPTURE...");
  Wire.begin();
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true);
  Serial.println("MOTION CAPTURE INITIALIZED");
}

void MotionCapture::setup() {

}

float MotionCapture::calculateRotation() {
  mpu6050.update();
  float angleY = mpu6050.getAngleY();
  
  return angleY;
}
