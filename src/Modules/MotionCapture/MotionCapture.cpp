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
  int lastExpression = -1;
  Serial.println("MOTION CAPTURE INITIALIZED");
}

void MotionCapture::setup() {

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

float filteredNoteValue = 0.0f;
int lastNote = -1;
int noteChangeCount = 0;
const int MAX_COUNT_CHANGE_COUNT = 1;
float lastMotionRead = 0;

int MotionCapture::getNoteValue()
{
    if (millis() - lastMotionRead < 20) {
        return lastNote;
    }
    lastMotionRead = millis();
    mpu6050.update();

    float pitch = mpu6050.getAngleX();

    filteredNoteValue =
        filteredNoteValue * 0.20f +
        pitch * 0.80f;
    int newNote = map(
        (int)filteredNoteValue,
        0,
          120,
          0,
          4
    );

    newNote = constrain(
        newNote,
        0,
        4
    );
    if (newNote != lastNote && noteChangeCount < MAX_COUNT_CHANGE_COUNT) {
      noteChangeCount++;
      return lastNote;
    }

    lastNote = newNote;
    noteChangeCount = 0;
    return newNote;
}

float filteredPitch = 0.0f;
int lastExpression = -1;

int MotionCapture::getExpressionValue()
{
    mpu6050.update();

    float pitch = mpu6050.getAngleY();

    filteredPitch =
        filteredPitch * 0.95f +
        pitch * 0.05f;
    int expression = map(
        (int)filteredPitch,
        -15,
          20,
          0,
          127
    );

    expression = constrain(
        expression,
        0,
        127
    );

    if(expression < 5)
        expression = 0;

    if(abs(expression - lastExpression) < 2)
        return lastExpression;

    lastExpression = expression;
    return expression;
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

    // Serial.println("SUSTAIN: " + String(newSustain > 100) + "   " + String(newSustain));

    return newSustain > 100;
}

