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
    InternalMemoryManager& newInternalMemoryManager,
    BleMidi& newBleMidi) {
  motionCapture = &newMotionCapture;
  expressionSelector = &newExpressionSelector;
  sustainSelector = &newSustainSelector;
  scaleNoteSelector = &newScaleNoteSelector;
  memoryManager = &newInternalMemoryManager;
  bleMidi = &newBleMidi;
  motionCapture->initializeMotionCapture();
}

// MODE STARTUP METHODS
void DeviceModes::onSetupStart() {
  bleConfig.begin(memoryManager);
  currentState = SETUP_STATE;
  Serial.println("SETUP MODE Executing...");
}

void DeviceModes::onInstrumentStart() {
  bleMidi->startBleMidiConection();
  memoryManager->updateVariables();
  currentState = EXECUTE_STATE;
  Serial.println("INSTRUMENT MODE Executing...");
}

// STATE MODE SELECTION
void DeviceModes::execute() {
  if (currentState == SELECTION_STATE) {
    onSelectionMode();
  } else if (currentState == SETUP_STATE) {
    onSetupMode();
  } else if (currentState == EXECUTE_STATE) {
    onInstrumentMode();
  }
}


// DEVICE OPERATIVE MODE METHODS

void DeviceModes::onSelectionMode() {
  onInstrumentStart();
  // onSetupStart();
  delay(10);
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
