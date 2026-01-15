#include "DeviceModes.hpp"
#include "Modules/BLEConfig/BLEConfig.hpp"

BLEConfig bleConfig = BLEConfig();

DeviceModes::DeviceModes() {}

void DeviceModes::begin(MotionCapture newMotionCapture, InternalMemoryManager internalMemoryManager, ScalesController newScalesController, VolumeController newVolumeController, BleMidi newBleMidi) {
  motionCapture = newMotionCapture;
  memoryManager = internalMemoryManager;
  scalesController = newScalesController;
  volumeController = newVolumeController;
  bleMidi = newBleMidi;
  newMotionCapture.initializeMotionCapture();
  bleConfig.begin(&internalMemoryManager);
}

// MODE STARTUP METHODS
void DeviceModes::onSetupStart() {
  currentState = SETUP_STATE;
}

void DeviceModes::onInstrumentStart() {
  memoryManager.updateVariables();
  scalesController.setup(memoryManager);
  volumeController.setup(memoryManager);
  currentState = EXECUTE_STATE;
}

// STATE MODE SELECTION
void DeviceModes::execute() {
  if (currentState == SELECTION_STATE) {
    onSelectionMode();
  } else if (currentState == SETUP_STATE) {
    Serial.println("SETUP MODE Executing...");
    onSetupMode();
  } else if (currentState == EXECUTE_STATE) {
    Serial.println("INSTRUMENT MODE Executing...");
    onInstrumentMode();
  }
}


// DEVICE OPERATIVE MODE METHODS

void DeviceModes::onSelectionMode() {
  onInstrumentStart();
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
  int scaleNote = scalesController.getScaleNote(rotationAngle);
  bool noteSustain = scalesController.getSustainState();
  MotionDataResult motionData = {
    scaleNote,
    noteSustain,
    0
  };
  Serial.print("Note: "); Serial.println(motionData.note);
  bleMidi.sendNote(motionData);
  delay(10);
}

