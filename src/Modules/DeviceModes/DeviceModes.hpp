#ifndef DEVICE_MODES_HPP
#define DEVICE_MODES_HPP

#include "Modules/Capture/MotionCapture.hpp"
#include "Modules/Selectors/ExpressionSelector.hpp"
#include "Modules/Selectors/SustainSelector.hpp"
#include "Modules/Selectors/ScaleNoteSelector.hpp"
#include "Modules/Selectors/SetupGestureSelector.hpp"
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"
#include "Modules/BleMidi/BleMidi.hpp"

enum class DeviceState {
  Selection,
  Setup,
  Instrument
};

// Time window, right after boot, during which holding the setup gesture
// (all 3 scale fingers at once) switches the device into Setup mode.
// Elapsing this window without the gesture defaults to Instrument mode.
const unsigned long SETUP_GESTURE_WINDOW_MS = 2000;

class DeviceModes {
  private:
    DeviceState currentState = DeviceState::Selection;
    unsigned long selectionStartTime = 0;
    MotionCapture* motionCapture;
    ExpressionSelector* expressionSelector;
    SustainSelector* sustainSelector;
    ScaleNoteSelector* scaleNoteSelector;
    SetupGestureSelector* setupGestureSelector;
    InternalMemoryManager* memoryManager;
    BleMidi* bleMidi;

  public:
    DeviceModes();
    void begin(MotionCapture& newMotionCapture,
      ExpressionSelector& newExpressionSelector,
      SustainSelector& newSustainSelector,
      ScaleNoteSelector& newScaleNoteSelector,
      SetupGestureSelector& newSetupGestureSelector,
      InternalMemoryManager& internalMemoryManager,
      BleMidi& newBleMidi);
    void execute();
    void onSelectionMode();
    void onSetupMode();
    void onSetupStart();
    void onInstrumentMode();
    void onInstrumentStart();
};

#endif // DEVICE_MODES_HPP
