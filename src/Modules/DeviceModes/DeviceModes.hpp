#ifndef DEVICE_MODES_HPP
#define DEVICE_MODES_HPP

#include "Modules/Capture/MotionCapture.hpp"
#include "Modules/Selectors/ExpressionSelector.hpp"
#include "Modules/Selectors/SustainSelector.hpp"
#include "Modules/Selectors/ScaleNoteSelector.hpp"
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"
#include "Modules/BleMidi/BleMidi.hpp"

const int SELECTION_STATE = 0;
const int SETUP_STATE = 1;
const int EXECUTE_STATE = 2;

class DeviceModes {
  private:
    bool isOnSetup = false;
    bool isOnSelection = true;
    int currentState = SELECTION_STATE;
    MotionCapture* motionCapture;
    ExpressionSelector* expressionSelector;
    SustainSelector* sustainSelector;
    ScaleNoteSelector* scaleNoteSelector;
    InternalMemoryManager* memoryManager;
    BleMidi* bleMidi;

  public:
    DeviceModes();
    void begin(MotionCapture& newMotionCapture,
      ExpressionSelector& newExpressionSelector,
      SustainSelector& newSustainSelector,
      ScaleNoteSelector& newScaleNoteSelector,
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
