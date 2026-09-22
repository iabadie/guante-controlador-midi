#ifndef GYRO_NOTE_SELECTOR_HPP
#define GYRO_NOTE_SELECTOR_HPP

#include "Modules/Capture/MotionCapture.hpp"

// Turns the raw gyroscope pitch angle (MotionCapture) into a note-cell
// index (0-4) within the currently selected scale.
class GyroNoteSelector {
  private:
    MotionCapture* motionCapture;
    float filteredNoteValue = 0.0f;
    int lastNote = -1;
    int noteChangeCount = 0;
    unsigned long lastMotionRead = 0;

  public:
    GyroNoteSelector(MotionCapture& motionCapture);
    int GetNote();
};

#endif // GYRO_NOTE_SELECTOR_HPP
