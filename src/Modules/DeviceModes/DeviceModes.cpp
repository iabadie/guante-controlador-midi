#include "DeviceModes.hpp"
#include "Modules/BLEConfig/BLEConfig.hpp"

BLEConfig bleConfig = BLEConfig();

DeviceModes::DeviceModes() {}

void DeviceModes::begin(MotionCapture newMotionCapture, InternalMemoryManager internalMemoryManager, ScalesController newScalesController, BleMidi newBleMidi) {
  motionCapture = newMotionCapture;
  memoryManager = internalMemoryManager;
  scalesController = newScalesController;
  bleMidi = newBleMidi;

  newMotionCapture.initializeMotionCapture();
  bleConfig.begin(&internalMemoryManager);
}

// Start method

void DeviceModes::onSetupStart() {
  isOnSelection = false;
  isOnSetup = true;
}

void DeviceModes::onInstrumentStart() {
  memoryManager.updateVariables();
  scalesController.setup(memoryManager);
  isOnSetup = false;
}

// Execution selector
void DeviceModes::execute() {
  if (isOnSelection) {
    onSelectionMode();
  } else if (isOnSetup) {
    Serial.println("SETUP MODE Executing...");
    onSetupMode();
  } else {
    Serial.println("INSTRUMENT MODE Executing...");
    onInstrumentMode();
  }
}


// Device operation Modes

void DeviceModes::onSelectionMode() {
  onSetupStart();
  delay(10);
}

void DeviceModes::onSetupMode() {
  
  float distance = motionCapture.calculateDistance();
  float rotation = motionCapture.calculateRotation();
  // Serial.print("Distance: "); Serial.print(distance); Serial.print(" cm - ");
  // Serial.print("Rotation: "); Serial.print(rotation); Serial.println(" °");
  String r = String(rotation, 2);
  String d = String(distance, 2);
  
  bleConfig.notifyDistance(d.c_str());
  bleConfig.notifyRotation(r.c_str());
  delay(1000);
}

void DeviceModes::onInstrumentMode() {
  float rotationAngle = motionCapture.calculateRotation();
  scalesController.checkCurrentScaleState();
  int scaleNote = scalesController.getScaleNote(rotationAngle);
  MotionDataResult motionData = {
    scaleNote,
    true,
    0
  };
  Serial.print("Note: "); Serial.println(motionData.note);
  bleMidi.sendNote(motionData);
  delay(10);
}

