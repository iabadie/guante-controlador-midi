#include "DeviceModes.hpp"
#include "Modules/BLEConfig/BLEConfig.hpp"

BLEConfig bleConfig = BLEConfig();

DeviceModes::DeviceModes() {}

String scalesToString(const int* arr, size_t count) {
  String result;

  for (size_t i = 0; i < count; i++) {
    result += String(arr[i]);
    if (i < count - 1) result += " ";
  }

  return result;
}

void DeviceModes::begin(MotionCapture& newMotionCapture,
    InternalMemoryManager& newInternalMemoryManager,
    ScalesController& newScalesController,
    VolumeController& newVolumeController,
    BleMidi& newBleMidi) {
  motionCapture = &newMotionCapture;
  memoryManager = &newInternalMemoryManager;
  scalesController = &newScalesController;
  volumeController = &newVolumeController;
  bleMidi = &newBleMidi;
  motionCapture->initializeMotionCapture();
}

// MODE STARTUP METHODS
void DeviceModes::onSetupStart() {
  bleConfig.begin(memoryManager);
  currentState = SETUP_STATE;
}

void DeviceModes::onInstrumentStart() {
  bleMidi->startBleMidiConection();
  memoryManager->updateVariables();
  scalesController->setup(*memoryManager);
  volumeController->setup(*memoryManager);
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
  // onInstrumentStart();
  onSetupStart();
  delay(10);
}

void DeviceModes::onSetupMode() {
  float volume = volumeController->getVolumeMeasure();
  float rotation = motionCapture->calculateRotation();
  int* scalesPointer = memoryManager->getScales();
  String scalesStr = scalesToString(scalesPointer, 15);
  String r = String(rotation, 2);
  String v = String(volume, 0);
  Serial.println("SCALES SENT: " + scalesStr);
  Serial.println("VOLUME SENT: " + v);
  bleConfig.notifyScalesRange(scalesStr.c_str());
  bleConfig.notifyVolume(v.c_str());
  bleConfig.notifyRotation(r.c_str());
  delay(1000);
}

void DeviceModes::onInstrumentMode() {
  float rotationAngle = motionCapture->calculateRotation();
  int scaleNote = scalesController->getScaleNote(rotationAngle);
  bool noteSustain = scalesController->getSustainState();
  float volume = volumeController->getCurrentVolume();
  
  MotionDataResult motionData = {
    scaleNote,
    noteSustain,
    0
  };

  // Serial.print("Rotation: "); Serial.println(rotationAngle);
  // Serial.print("Note: "); Serial.println(motionData.note);
  // Serial.print(", Sus: "); Serial.println(motionData.isSustain);
  // Serial.print("ScaleSwitch: "); Serial.println(scalesController->getScaleSwitchState());
  // Serial.print(", Vol: "); Serial.println(volume);

  bleMidi->sendNote(motionData);
  delay(200);
}

