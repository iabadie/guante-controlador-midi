#include <Arduino.h>
#include "Modules/BleMidi/BleMidi.hpp"
#include "Modules/DeviceModes/DeviceModes.hpp"
#include "Modules/MotionCapture/MotionCapture.hpp"
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"
#include "Modules/ScalesController/ScalesController.hpp"
#include "Modules/VolumeController/VolumeController.hpp"


MotionCapture motionCapture = MotionCapture();
BleMidi blemidi = BleMidi();
DeviceModes deviceModes = DeviceModes();
InternalMemoryManager internalMemoryManager = InternalMemoryManager();
ScalesController scalesController = ScalesController();
VolumeController volumeController = VolumeController();

void setup() {
  Serial.begin(115200);
  internalMemoryManager.begin();
  deviceModes.begin(motionCapture, internalMemoryManager, scalesController, volumeController, blemidi);
}

void loop() { 
  deviceModes.execute();
}


