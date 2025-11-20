#include <Arduino.h>
#include "Modules/BleMidi/BleMidi.hpp"
#include "Modules/DeviceModes/DeviceModes.hpp"
#include "Modules/MotionCapture/MotionCapture.hpp"
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"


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
}
