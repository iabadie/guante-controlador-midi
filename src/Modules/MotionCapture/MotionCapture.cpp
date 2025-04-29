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

int freq = 2000;
int channel = 0;
int resolution = 8;
// const int TONE_MIN_VALUE = 0;
// const int TONE_MAX_VALUE = 180;
// const int VOLUME_MIN_VALUE = -50;
// const int VOLUME_MAX_VALUE = 60;
const int SANITY_CYCLES = 10;
// const int SPACE_OFFSET = 90;
const float ANGLE_MIN = -60.0; // grados
const float ANGLE_MAX = 60.0;  // grados
const int NOTES[] = {
  76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87
};
const int NUM_NOTES = sizeof NOTES / sizeof 1;
const int NEW_NOTE_THRESHOLD = 150;
int newNoteThresholdCount = 0;

// const float notes[] = {
// // C,  C#,    D,   D#,   E,   F,   F#,   G,   G#,   A,   A#,   B
// // 131, 139, 147, 156, 165, 175, 185, 196, 208, 220, 233, 247, // Octave 3
// // 262, 277, 294, 311, 330, 349, 370, 392, 415, 440, 466, 494, // Octave 4
// // 523, 554, 587, 622, 659, 698, 740, 784, 831, 880, 932, 988  // Octave 5
// // };
// // 329.63, 349.23, 369.99, 392.00, 415.30, 440.00, 466.16, 493.88, 523.25, 554.37, 587.33, 622.25,
//                       659.25, 698.46, 739.99, 783.99, 830.61, 880.00, 932.33, 987.77, 1046.50, 1108.73, 1174.66, 1244.51
// // 1318.51, 1396.91, 1479.98, 1567.98, 1661.22, 1760.00, 1864.66, 1975.53, 2093.00, 2217.46, 2349.32, 2489.02
// // 660, 740, 831, 880, 932, 988
// };

MotionCapture::MotionCapture(){}

void MotionCapture::initializeMotionCapture() {
  Wire.begin();
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true);
}

void MotionCapture::setupCaptureRange() {

}

// Parámetros
// const float G = 9.81; // m/s2
// const float THRESHOLD = 0.3 * G;          // Umbral para ignorar pequeños movimientos (en g)
// const float CELL_SIZE = 0.5;            // Tamaño de "una casilla" en aceleración acumulada
// const float CELL_SIZE_CM = 15; 


// Escala de notas
// const char* notes[NUM_NOTES] = {
//   "C4", "D4", "E4", "F4", "G4", "A4", "B4", "C5",
//   "D5", "E5", "F5", "G5", "A5", "B5", "C6", "D6"
// };
float accumulatedMotionVelocity = 0.0;  // Movimiento acumulado
float accumulatedMotion = 0.0;           
int currentCell = 0;                     // Casilla actual
unsigned long lastUpdateTime = 0;         // Último tiempo de actualización
unsigned long lastMovementTime = 0;       // Última vez que hubo movimientoosición)
float maxAcc = 0;
int skipCyclesCount = 0;

void printNote() {
  Serial.print("Ángulo actual: ");
  Serial.print(mpu6050.getAngleY());
  Serial.print("°  |  Nota: ");
  Serial.println(currentCell);
}

MotionDataResult MotionCapture::calculateMotion() {

  mpu6050.update();
  if (newNoteThresholdCount < NEW_NOTE_THRESHOLD) {
    newNoteThresholdCount += 10;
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
