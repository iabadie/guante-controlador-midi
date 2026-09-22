#ifndef GYRO_NOTE_SELECTOR_HPP
#define GYRO_NOTE_SELECTOR_HPP

#include "Modules/Capture/IMotionCapture.hpp"

// Turns the raw gyroscope pitch angle (IMotionCapture) into a note-cell
// index (0-4) within the currently selected scale.
class GyroNoteSelector {
  private:
    IMotionCapture* motionCapture;
    float minRange = 0;
    float maxRange = 120;
    float filteredNoteValue = 0.0f;
    int lastNote = -1;
    int noteChangeCount = 0;
    unsigned long lastMotionRead = 0;

  public:
    GyroNoteSelector(IMotionCapture& motionCapture);
    void SetRange(float min, float max);
    int GetNote();
};

#endif // GYRO_NOTE_SELECTOR_HPP
