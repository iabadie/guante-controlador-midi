#include <Arduino.h>
#include "Modules/BleMidi/BleMidi.hpp"
#include "Modules/DeviceModes/DeviceModes.hpp"
#include "Modules/MotionCapture/MotionCapture.hpp"
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"


MotionCapture motionCapture = MotionCapture();
BleMidi blemidi = BleMidi();
DeviceModes deviceModes = DeviceModes();
InternalMemoryManager internalMemoryManager = InternalMemoryManager();
ScalesController scalesController = ScalesController();


void setup() {
  Serial.begin(115200);
  internalMemoryManager.begin();
  deviceModes.begin(motionCapture, internalMemoryManager, scalesController, blemidi);
}

void loop() { 
  deviceModes.execute();
}


