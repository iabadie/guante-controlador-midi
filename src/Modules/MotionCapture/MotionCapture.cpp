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

// DISNTACE SENSOR
const int trigPin = 5;
const int echoPin = 18;

//define sound speed in cm/uS
#define SOUND_SPEED 0.034
#define CM_TO_INCH 0.393701

// END DISTANCE SENSOR

#define VOLUME 32

MPU6050 mpu6050(Wire);

const float ANGLE_MIN = -60.0; // grados
const float ANGLE_MAX = 60.0;  // grados

const int NOTES[] = { // PENTATONICA DESDE DO5 1 octava
  72, 74, 76, 79, 81, 84
};
const int NUM_NOTES = sizeof NOTES / sizeof 1;
const int NEW_NOTE_THRESHOLD = 5;

int newNoteThresholdCount = 0;
int currentCell = 0;                     // Casilla actual

MotionCapture::MotionCapture(){
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void MotionCapture::initializeMotionCapture() {
  Serial.println("INITIALIZING MOTION CAPTURE...");
  Wire.begin();
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true);
  Serial.println("MOTION CAPTURE INITIALIZED");
}

void MotionCapture::setupCaptureRange() {

}

void printNote() {
  Serial.print("Ángulo actual: ");
  Serial.print(mpu6050.getAngleY());
  Serial.print("°  |  Nota: ");
  Serial.println(currentCell);
}

float MotionCapture::calculateRotation() {

  mpu6050.update();
  // Obtener el ángulo deseado (por ejemplo, en Y)
  float angleY = mpu6050.getAngleY(); // Asegurate de que sea el eje correcto para tu rotación
  
  return angleY;
}

float MotionCapture::calculateDistance() {
  long duration;
  float distanceCm;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Reads the echoPin, returns the sound wave travel time in microseconds
  duration = pulseIn(echoPin, HIGH);
  
  // Calculate the distance
  distanceCm = duration * SOUND_SPEED/2;
  
  // Prints the distance in the Serial Monitor
  Serial.print("Distance (cm): ");
  Serial.println(distanceCm);
  return distanceCm;
}

MotionDataResult MotionCapture::createMotionDataResult(float angle, float distance) {
  float angleY = angle;
  if (angleY < ANGLE_MIN) angleY = ANGLE_MIN;
  if (angleY > ANGLE_MAX) angleY = ANGLE_MAX;

  // Mapear ángulo a índice de celda
  int newCell = (int)(((angleY - ANGLE_MIN) / (ANGLE_MAX - ANGLE_MIN)) * NUM_NOTES);
  if (newCell >= NUM_NOTES) newCell = NUM_NOTES - 1;
  if (newCell < 0) newCell = 0;

  // Solo si cambió de celda
  if (newCell != currentCell && newNoteThresholdCount >= NEW_NOTE_THRESHOLD) {
    newNoteThresholdCount = 0;
    currentCell = newCell;
  } else if (newNoteThresholdCount < NEW_NOTE_THRESHOLD) {
    newNoteThresholdCount += 1;
    MotionDataResult motionData = {
      NOTES[currentCell],
      true,
      0
    };
    return motionData;
  }

  MotionDataResult motionData = {
    NOTES[currentCell],
    true,
    0
  };
}