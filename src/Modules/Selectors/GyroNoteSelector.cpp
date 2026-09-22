#include "GyroNoteSelector.hpp"
#include "Arduino.h"

const int MAX_NOTE_CHANGE_COUNT = 1;

GyroNoteSelector::GyroNoteSelector(IMotionCapture& newMotionCapture) {
  motionCapture = &newMotionCapture;
}

void GyroNoteSelector::SetRange(float min, float max) {
  minRange = min;
  maxRange = max;
}

int GyroNoteSelector::GetNote()
{
    if (millis() - lastMotionRead < 20) {
        return lastNote;
    }
    lastMotionRead = millis();

    float pitch = motionCapture->getAngleX();

    filteredNoteValue =
        filteredNoteValue * 0.20f +
        pitch * 0.80f;
    int newNote = map(
        (int)filteredNoteValue,
        (int)minRange,
          (int)maxRange,
          0,
          4
    );

    newNote = constrain(
        newNote,
        0,
        4
    );
    if (newNote != lastNote && noteChangeCount < MAX_NOTE_CHANGE_COUNT) {
      noteChangeCount++;
      return lastNote;
    }

    lastNote = newNote;
    noteChangeCount = 0;
    return newNote;
}
