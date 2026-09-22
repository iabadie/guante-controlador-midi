#include "ScaleNoteSelector.hpp"

const int SCALE_NOTES_AMOUNT = 5;

// Hardcoded scales to quickly iterate on the gesture/feel without needing to
// configure real scales from the companion app yet.
const int testScales[] = {
    60, 62, 64, 65, 67,
    69, 70, 72, 74, 76,
    77, 79, 81, 82, 84
};

ScaleNoteSelector::ScaleNoteSelector(GyroNoteSelector& newGyroNoteSelector, ScaleSelector& newScaleSelector) {
  gyroNoteSelector = &newGyroNoteSelector;
  scaleSelector = &newScaleSelector;
}

void ScaleNoteSelector::SetNoteRange(float min, float max) {
  gyroNoteSelector->SetRange(min, max);
}

int ScaleNoteSelector::GetNote() {
  int noteCell = gyroNoteSelector->GetNote();
  int currentSelectedScale = scaleSelector->GetCurrentScale();

  if (currentSelectedScale == -1 || noteCell == -1) {
    return -1;
  }

  // return scales[(currentSelectedScale * SCALE_NOTES_AMOUNT) + noteCell];
  return testScales[(currentSelectedScale * SCALE_NOTES_AMOUNT) + noteCell];
}
