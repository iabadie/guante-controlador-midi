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


/* 
SENSOR FLEX
3.3V -----[ Resistencia fija ]-----+-----[ Sensor Flex ]----- GND
                                   |
                                Pin ADC - GPIO34 - pin 10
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

void MotionCapture::setup() {

}

float MotionCapture::calculateRotation() {
  mpu6050.update();
  float angleY = mpu6050.getAngleY();
  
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
