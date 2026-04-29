#include "ScalesController.hpp"

// PINOUT
const int TOUCH_SCALE = 14; // I/O from touch sensor TTP223 - GPIO 14
const int TOUCH_SUSTAIN = 26; // Second touch sensor (GPIO 26)
const int FLEX = 34;

// CONFIG CONSTANTS
const int NEW_NOTE_THRESHOLD = 5;
const int SCALE_NOTES_AMOUNT = 5;
const int MAX_SCALES_AMOUNT = 3;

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
  notesCount = sizeof scales / sizeof 1;  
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

  // Mapear ángulo a índice de celda
  int newCell = (int)(((angleY - minAngleRange) / (maxAngleRange - minAngleRange)) * notesCount);
  if (newCell >= notesCount) newCell = notesCount - 1;
  if (newCell < 0) newCell = 0;

  // Solo si cambió de celda
  if (newCell != currentCell && newNoteThresholdCount >= NEW_NOTE_THRESHOLD) {
    newNoteThresholdCount = 0;
    currentCell = newCell;
  } else if (newNoteThresholdCount < NEW_NOTE_THRESHOLD) {
    newNoteThresholdCount += 1;
  }
  return scales[(currentSelectedScale * SCALE_NOTES_AMOUNT) + currentCell];
}