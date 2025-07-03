#include "MotionCapture.hpp"
#include <MPU6050_tockn.h>
/*
*** MPU 6050 Pinout ***
https://randomnerdtutorials.com/esp32-mpu-6050-accelerometer-gyroscope-arduino/

VCC	Power the sensor (3.3V or 5V)
GND	Common GND
SCL	SCL pin for I2C communication (GPIO 22)
SDA	SDA pin for I2C communication (GPIO 21)
XDA	Used to interface other I2C sensors with the MPU-6050
XCL	Used to interface other I2C sensors with the MPU-6050
AD0	Use this pin to change the I2C address
INT	Interrupt pin – can be used to indicate that new measurement data is available

*/


#define VOLUME 32

MPU6050 mpu6050(Wire);

const float ANGLE_MIN = -60.0; // grados
const float ANGLE_MAX = 60.0;  // grados

const int NOTES[] = { // PENTATONICA DESDE DO5 1 octava
  72, 74, 76, 79, 81, 84
};
const int NUM_NOTES = sizeof NOTES / sizeof 1;
const int NEW_NOTE_THRESHOLD = 150;

int newNoteThresholdCount = 0;
int currentCell = 0;                     // Casilla actual

MotionCapture::MotionCapture(){}

void MotionCapture::initializeMotionCapture() {
  Wire.begin();
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true);
}

void MotionCapture::setupCaptureRange() {

}

void printNote() {
  Serial.print("Ángulo actual: ");
  Serial.print(mpu6050.getAngleY());
  Serial.print("°  |  Nota: ");
  Serial.println(currentCell);
}

MotionDataResult MotionCapture::calculateMotion() {

  mpu6050.update();
  if (newNoteThresholdCount < NEW_NOTE_THRESHOLD) {
    newNoteThresholdCount += 20;
    MotionDataResult motionData = {
      NOTES[currentCell],
      true,
      0
    };
    return motionData;
  }
  // Obtener el ángulo deseado (por ejemplo, en Y)
  float angleY = mpu6050.getAngleY(); // Asegurate de que sea el eje correcto para tu rotación

  // Limitar el ángulo al rango esperado
  if (angleY < ANGLE_MIN) angleY = ANGLE_MIN;
  if (angleY > ANGLE_MAX) angleY = ANGLE_MAX;

  // Mapear ángulo a índice de celda
  int newCell = (int)(((angleY - ANGLE_MIN) / (ANGLE_MAX - ANGLE_MIN)) * NUM_NOTES);
  if (newCell >= NUM_NOTES) newCell = NUM_NOTES - 1;
  if (newCell < 0) newCell = 0;

  // Solo si cambió de celda
  if (newCell != currentCell) {
    newNoteThresholdCount = 0;
    currentCell = newCell;
  }

  MotionDataResult motionData = {
    NOTES[currentCell],
    true,
    0
  };
  return motionData;
}
