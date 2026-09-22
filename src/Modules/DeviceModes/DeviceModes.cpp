#include "DeviceModes.hpp"
#include "Modules/BLEConfig/BLEConfig.hpp"
#include "Modules/HallSensorCapture/HallSensorCapture.hpp"
#include "Modules/HallSensorCapture/ScaleSelectorSensor.hpp"
#include "Modules/HallSensorCapture/NoteSelectorSensor.hpp"
#include "Modules/HallSensorCapture/SustainSelectorSensor.hpp"
#include "Modules/TouchSensorCapture/TouchSensorCapture.hpp"
#include "Modules/Utils/Ports.cpp"

BLEConfig bleConfig = BLEConfig();
TouchSensorCapture* scaleSelector1 = new TouchSensorCapture(I4_PORT, 1);
TouchSensorCapture* scaleSelector2 = new TouchSensorCapture(I2_PORT, 2);
TouchSensorCapture* scaleSelector3 = new TouchSensorCapture(I3_PORT, 3);
// HallSensorCapture* scaleSelectorSensor = new ScaleSelectorSensor(HALL_PORT_32, 1);
// HallSensorCapture* sustainSelectorSensor = new SustainSelectorSensor(HALL_PORT_35, 2);
// TouchSensorCapture* sustainSelectorSensor = new TouchSensorCapture(HALL_PORT_35, 2);
// HallSensorCapture* noteSelectorSensor = new NoteSelectorSensor(HALL_PORT_35, 2);
// HallSensorCapture* sustainSelectorSensor = new SustainSelectorSensor(HALL_PORT_34, 3);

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
  Serial.println("SETUP MODE Executing...");
}

void DeviceModes::onInstrumentStart() {
  bleMidi->startBleMidiConection();
  memoryManager->updateVariables();
  scalesController->setup(*memoryManager);
  volumeController->setup(*memoryManager);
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
  CCParameters ccParameters;
  OPParameters oppParameters;

  // Note:
  int scale1Active = scaleSelector1->GetSensorValue();
  int scale2Active = scaleSelector2->GetSensorValue();
  int scale3Active = scaleSelector3->GetSensorValue();
  int noteValue = motionCapture->getNoteValue();
  int expressionBend = motionCapture->getExpressionValue();
  int scaleNote = scalesController->getScaleNote(scale1Active, scale2Active, scale3Active, noteValue);

  int sendNote = 0;
  if (scaleNote != -1) {
    sendNote = 1;
  }
  // Expressiveness
  oppParameters.sendNote = sendNote;
  // ccParameters.expresion = constrain(map(motionCapture->getExpressionValue(), 0, 127, 8192, 10000), 8192, 10000);
  // ccParameters.sustain = motionCapture->isSustain();
  // int rot = map(motionCapture->calculateRotation(), -80, 80, 0, 127);
  MotionDataResult motionData = {
    scaleNote,
    ccParameters,
    oppParameters,
  };
  bleMidi->sendNote(motionData);
}
