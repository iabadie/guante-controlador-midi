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

float MotionCapture::calculateRotation() {
  mpu6050.update();
  float angleY = mpu6050.getAngleY();
  float gyroAngleY = mpu6050.getGyroAngleY();
  Serial.println("angle: " + String(angleY) + "       gyro: " + String(gyroAngleY));

  return angleY;
}

unsigned long lastShakeTime = 0;
const unsigned long SHAKE_COOLDOWN = 500; // ms
bool shaking = false;
float lastAx = 0;
float lastAy = 0;
float lastAz = 0;

float shakeEnergy = 0;

bool MotionCapture::isShaking() {
  mpu6050.update();
  lastShakeTime = millis();
  if (shaking && millis() - lastShakeTime < SHAKE_COOLDOWN) {
    lastShakeTime = millis();
    return shaking;
  }

  float ax = mpu6050.getAccX();
  float ay = mpu6050.getAccY();
  float az = mpu6050.getAccZ();

  float delta = abs(ax - lastAx) + abs(ay - lastAy) + abs(az - lastAz);

  lastAx = ax;
  lastAy = ay;
  lastAz = az;

  shakeEnergy += delta;

  shakeEnergy *= 0.90;
  Serial.println("SHAKING: " + String(shakeEnergy));
  if (shakeEnergy > 3.0) {
    shakeEnergy = 0;
    shaking = true;
  } else {
    shaking = false;
  }

  return shaking;
}

float filteredSustainValue = 0.0f;

bool MotionCapture::isSustain()
{
    mpu6050.update();

    float pitch = mpu6050.getAngleY();

    filteredSustainValue =
        filteredSustainValue * 0.95f +
        pitch * 0.05f;
    int newSustain = map(
        (int)filteredSustainValue,
        -15,
          20,
          0,
          127
    );

    newSustain = constrain(
        newSustain,
        0,
        127
    );

    return newSustain > 100;
}

/**
 * @brief Raw pitch angle (X axis) reading, used by the note selection logic.
 *
 * @return float
 */
float MotionCapture::getAngleX() {
  mpu6050.update();
  return mpu6050.getAngleX();
}

/**
 * @brief Raw roll angle (Y axis) reading, used by the expression/rotation logic.
 *
 * @return float
 */
float MotionCapture::getAngleY() {
  mpu6050.update();
  return mpu6050.getAngleY();
}
