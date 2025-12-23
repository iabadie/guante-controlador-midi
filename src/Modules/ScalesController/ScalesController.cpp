#include "ScalesController.hpp"

// PINOUT
const int TOUCH_PIN = 18; // I/O from touch sensor TTP223

// CONFIG CONSTANTS
const int NEW_NOTE_THRESHOLD = 5;
const int SCALE_NOTES_AMOUNT = 5;

// live variables to clean detected signals
int newNoteThresholdCount = 0;

ScalesController::ScalesController(){
  pinMode(TOUCH_PIN, INPUT);
}

void ScalesController::setup(InternalMemoryManager internalMemoryManager) {
  minAngleRange = internalMemoryManager.getMinRange();
  maxAngleRange = internalMemoryManager.getMaxRange();
  scales = internalMemoryManager.getScales();
  notesCount = sizeof scales / sizeof 1;
}

int ScalesController::getCurrentScale() {
  return currentSelectedScale;
}


void ScalesController::checkCurrentScaleState() {
  int s = digitalRead(TOUCH_PIN);
  if (s == HIGH && !sensorPressed) {
    sensorPressed = true;
    currentSelectedScale = (currentSelectedScale + 1) % 3;
    newNoteThresholdCount = 100; // to force to reinterpretation of the next note
  } else if (s == LOW && sensorPressed) {
    sensorPressed = false;
  }
}

int ScalesController::getScaleNote(float receivedAngleData) {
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