#include <Arduino.h>
#include "Modules/BleMidi/BleMidi.hpp"
#include "Modules/DeviceModes/DeviceModes.hpp"
#include "Modules/MotionCapture/MotionCapture.hpp"
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"
// #include "Modules/BLEConfig/BLEConfig.hpp"

// #define VOLUME_FLEX_PIN 32
// Measure the voltage at 5V and the actual resistance of your
// 47k resistor, and enter them below:
// const float VCC = 3.3; // Measured voltage of Ardunio 5V line
// const float R_DIV = 500.0; // Measured resistance of 500 resistor

// Upload the code, then try to adjust these values to more
// accurately calculate bend degree.
// const float STRAIGHT_RESISTANCE = 100.0;
// const float BEND_RESISTANCE = 250.0;

MotionCapture motionCapture = MotionCapture();
BleMidi blemidi = BleMidi();
DeviceModes deviceModes = DeviceModes();
InternalMemoryManager internalMemoryManager = InternalMemoryManager();

int current_mode = -1;

void setup() {
  Serial.begin(115200);
  internalMemoryManager.begin();
  deviceModes.begin(motionCapture, internalMemoryManager);
}

void loop() { 
  deviceModes.execute();
  delay(10);
}
