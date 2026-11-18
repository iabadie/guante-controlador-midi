#ifndef SCALE_NOTE_SELECTOR_HPP
#define SCALE_NOTE_SELECTOR_HPP

#include "Modules/Selectors/GyroNoteSelector.hpp"
#include "Modules/Selectors/ScaleSelector.hpp"

// Combines the note cell picked by the gyroscope (GyroNoteSelector) with the
// scale picked by touch (ScaleSelector) into an actual MIDI note. Each of
// those two selectors stays independent/swappable on its own; this class is
// only the small piece that needs both at once.
class ScaleNoteSelector {
  private:
    GyroNoteSelector* gyroNoteSelector;
    ScaleSelector* scaleSelector;
    int* scales = nullptr;

  public:
    ScaleNoteSelector(GyroNoteSelector& gyroNoteSelector, ScaleSelector& scaleSelector);

    // Passthrough so DeviceModes can configure the note range without
    // needing to know about GyroNoteSelector directly.
    void SetNoteRange(float min, float max);

    void SetScales(int* newScales);

    /**
     * @brief Returns the MIDI note for the currently active scale and note
     * cell. Returns -1 when no scale finger is active or the note cell is
     * invalid, meaning no note should be sent.
     */
    int GetNote();
};

#endif // SCALE_NOTE_SELECTOR_HPP
