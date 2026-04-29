#ifndef DEVICE_MODES_HPP
#define DEVICE_MODES_HPP

#include "Modules/MotionCapture/MotionCapture.hpp"
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"
#include "Modules/ScalesController/ScalesController.hpp"
#include "Modules/VolumeController/VolumeController.hpp"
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
    InternalMemoryManager* memoryManager;
    ScalesController* scalesController;
    VolumeController* volumeController;
    BleMidi* bleMidi;

  public:
    DeviceModes();
    void begin(MotionCapture& newMotionCapture,
      InternalMemoryManager& internalMemoryManager,
      ScalesController& newScalesController,
      VolumeController& newVolumeController,
      BleMidi& newBleMidi);
    void execute();
    void onSelectionMode();
    void onSetupMode();
    void onSetupStart();
    void onInstrumentMode();
    void onInstrumentStart();
};

#endif // DEVICE_MODES_HPP