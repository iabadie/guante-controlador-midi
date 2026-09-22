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
    ExpressionSelector& newExpressionSelector,
    SustainSelector& newSustainSelector,
    ScaleNoteSelector& newScaleNoteSelector,
    SetupGestureSelector& newSetupGestureSelector,
    InternalMemoryManager& newInternalMemoryManager,
    BleMidi& newBleMidi) {
  motionCapture = &newMotionCapture;
  expressionSelector = &newExpressionSelector;
  sustainSelector = &newSustainSelector;
  scaleNoteSelector = &newScaleNoteSelector;
  setupGestureSelector = &newSetupGestureSelector;
  memoryManager = &newInternalMemoryManager;
  bleMidi = &newBleMidi;
  motionCapture->initializeMotionCapture();
  selectionStartTime = millis();
}

// MODE STARTUP METHODS
void DeviceModes::onSetupStart() {
  bleConfig.begin(memoryManager);
  currentState = DeviceState::Setup;
  Serial.println("SETUP MODE Executing...");
}

void DeviceModes::onInstrumentStart() {
  bleMidi->startBleMidiConection();
  memoryManager->updateVariables();
  scaleNoteSelector->SetNoteRange(memoryManager->getMinNoteRange(), memoryManager->getMaxNoteRange());
  expressionSelector->SetRange(memoryManager->getMinExpressionRange(), memoryManager->getMaxExpressionRange());
  currentState = DeviceState::Instrument;
  Serial.println("INSTRUMENT MODE Executing...");
}

// STATE MODE SELECTION
void DeviceModes::execute() {
  switch (currentState) {
    case DeviceState::Selection:
      onSelectionMode();
      break;
    case DeviceState::Setup:
      onSetupMode();
      break;
    case DeviceState::Instrument:
      onInstrumentMode();
      break;
  }
}


// DEVICE OPERATIVE MODE METHODS

// Holds the device in Selection for SETUP_GESTURE_WINDOW_MS after boot,
// checking every tick for the 3-finger setup gesture. If it's detected,
// switches into Setup mode; otherwise, once the window elapses, defaults
// to Instrument mode.
void DeviceModes::onSelectionMode() {
  if (millis() - selectionStartTime < SETUP_GESTURE_WINDOW_MS) {
    if (setupGestureSelector->IsActive()) {
      onSetupStart();
    }
    return;
  }
  onInstrumentStart();
}

void DeviceModes::onSetupMode() {
  float rotation = motionCapture->calculateRotation();
  int* scalesPointer = memoryManager->getScales();
  String scalesStr = scalesToString(scalesPointer, 15);
  String r = String(rotation, 2);
  Serial.println("SCALES SENT: " + scalesStr);
  bleConfig.notifyScalesRange(scalesStr.c_str());
  bleConfig.notifyRotation(r.c_str());
  delay(1000);
}

void DeviceModes::onInstrumentMode() {
  CCParameters ccParameters;
  OPParameters oppParameters;

  int expressionBend = expressionSelector->GetExpression();
  int scaleNote = scaleNoteSelector->GetNote();

  int sendNote = 0;
  if (scaleNote != -1) {
    sendNote = 1;
  }
  // Expressiveness
  oppParameters.sendNote = sendNote;
  ccParameters.sustain = sustainSelector->IsSustainActive();
  ccParameters.expresion = constrain(map(expressionBend, 0, 127, 8192, 10000), 8192, 10000);
  MotionDataResult motionData = {
    scaleNote,
    ccParameters,
    oppParameters,
  };
  bleMidi->sendNote(motionData);
}
