#include "ScaleNoteSelector.hpp"

const int SCALE_NOTES_AMOUNT = 5;

const int MAX_MIDI_NOTE = 127;
const int MIDI_NOTE_OFFSET = 24;

ScaleNoteSelector::ScaleNoteSelector(GyroNoteSelector& newGyroNoteSelector, ScaleSelector& newScaleSelector) {
  gyroNoteSelector = &newGyroNoteSelector;
  scaleSelector = &newScaleSelector;
}

void ScaleNoteSelector::SetNoteRange(float min, float max) {
  gyroNoteSelector->SetRange(min, max);
}

void ScaleNoteSelector::SetScales(int* newScales) {
  scales = newScales;
}

int ScaleNoteSelector::GetNote() {
  int noteCell = gyroNoteSelector->GetNote();
  int currentSelectedScale = scaleSelector->GetCurrentScale();

  if (currentSelectedScale == -1 || noteCell == -1 || scales == nullptr) {
    return -1;
  }

  int noteIndex = scales[(currentSelectedScale * SCALE_NOTES_AMOUNT) + noteCell];
  if (noteIndex < 0) {
    return -1;
  }

  int midiNote = noteIndex + MIDI_NOTE_OFFSET;
  if (midiNote > MAX_MIDI_NOTE) {
    return -1;
  }

  return midiNote;
}
