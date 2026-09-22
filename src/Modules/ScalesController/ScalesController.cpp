#include "ScalesController.hpp"

// PINOUT
const int TOUCH_SCALE = 14; // I/O from touch sensor TTP223 - GPIO 14
const int TOUCH_SUSTAIN = 26; // Second touch sensor (GPIO 26)
const int FLEX = 34;

// CONFIG CONSTANTS
const int NEW_NOTE_THRESHOLD = 5;
const int SCALE_NOTES_AMOUNT = 5;
const int MAX_SCALES_AMOUNT = 3;

const int testScales[] = {
    60, 62, 64, 65, 67,
    69, 70, 72, 74, 76,
    77, 79, 81, 82, 84
};

// live variables to clean detected signals
int newNoteThresholdCount = 0;

ScalesController::ScalesController(){
  pinMode(TOUCH_SCALE, INPUT);
  pinMode(TOUCH_SUSTAIN, INPUT);
  pinMode(FLEX, INPUT);
}

void ScalesController::setup(InternalMemoryManager internalMemoryManager) {
  memoryManager = internalMemoryManager;
  updateVariables();
}

void ScalesController::updateVariables() {
  minAngleRange = memoryManager.getMinScaleRange();
  maxAngleRange = memoryManager.getMaxScaleRange();
  sustainActiveOnTouch = memoryManager.getSustainActive();
  scaleSwitchActiveOnTouch = memoryManager.getScaleSwitchActive();
  scales = memoryManager.getScales();
  notesCount = 5;
}

int ScalesController::getCurrentScale() {
  return currentSelectedScale;
}

bool ScalesController::getSustainState() {
  updateVariables();
  int sustainPin = digitalRead(TOUCH_SUSTAIN);
  if (sustainActiveOnTouch) {
    return sustainPin == HIGH;
  } else {
    return sustainPin == LOW;
  }
}

bool ScalesController::getScaleSwitchState() {
  updateVariables();
  int scaleSwitchPin = digitalRead(TOUCH_SCALE);
  if (scaleSwitchActiveOnTouch) {
    return scaleSwitchPin == HIGH;
  } else {
    return scaleSwitchPin == LOW;
  }
}


void ScalesController::checkCurrentScaleState() {
  updateVariables();
  bool scaleSwitchActive = getScaleSwitchState();
  if (scaleSwitchActive && !sensorPressed) {
    sensorPressed = true;
    currentSelectedScale = (currentSelectedScale + 1) % MAX_SCALES_AMOUNT;
    newNoteThresholdCount = 100; // to force to reinterpretation of the next note
  } else if (!scaleSwitchActive && sensorPressed) {
    sensorPressed = false;
  }
}

int ScalesController::getScaleNote(float receivedAngleData) {
  updateVariables();
  checkCurrentScaleState(); // To update the current scale to use before calculate the note
  float angleY = receivedAngleData;
  if (angleY < minAngleRange) angleY = minAngleRange;
  if (angleY > maxAngleRange) angleY = maxAngleRange;

  // map the angle between into a cell index
  int newCell = (int)(((angleY - minAngleRange) / (maxAngleRange - minAngleRange)) * notesCount);
  if (newCell >= notesCount) newCell = notesCount - 1;
  if (newCell < 0) newCell = 0;

  if (newCell != currentCell && newNoteThresholdCount >= NEW_NOTE_THRESHOLD) {
    newNoteThresholdCount = 0;
    currentCell = newCell;
  } else if (newNoteThresholdCount < NEW_NOTE_THRESHOLD) {
    newNoteThresholdCount += 1;
  }
  return scales[(currentSelectedScale * SCALE_NOTES_AMOUNT) + currentCell];
}

/**
 * @brief Receive 3 different sensor values and determinate the closest to zero with exception of the -1 values. Returns the closest one.
 * 
 * @param scale1SelectorActive Sensor 1 section read
 * @param scale2SelectorActive Sensor 2 section read
 * @param scale3SelectorActive Sensor 3 section read
 * @param noteSelectorSensor Note
 * @return int 
 */
int ScalesController::getScaleNote(int scale1SelectorActive, int scale2SelectorActive, int scale3SelectorActive, int noteSelectorSensor) {
  updateVariables();
  if ((scale1SelectorActive + scale2SelectorActive + scale3SelectorActive == 0) || noteSelectorSensor == -1) {
    return -1;
  }
  if (scale1SelectorActive == 1) {
    currentSelectedScale = 0;
  }
  if (scale2SelectorActive == 1) {
    currentSelectedScale = 1;
  }
  if (scale3SelectorActive == 1) {
    currentSelectedScale = 2;
  }
  if (noteSelectorSensor != -1) {
    currentCell = noteSelectorSensor;
  }

  // return scales[(currentSelectedScale * SCALE_NOTES_AMOUNT) + currentCell];
  return testScales[(currentSelectedScale * SCALE_NOTES_AMOUNT) + currentCell];
}