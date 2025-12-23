#ifndef DEVICE_MODES_HPP
#define DEVICE_MODES_HPP

#include "Modules/MotionCapture/MotionCapture.hpp"
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"
#include "Modules/ScalesController/ScalesController.hpp"
#include "Modules/BleMidi/BleMidi.hpp"

class DeviceModes {
  private:
    bool isOnSetup = false;
    bool isOnSelection = true;
    MotionCapture motionCapture;
    InternalMemoryManager memoryManager;
    ScalesController scalesController;
    BleMidi bleMidi;

  public:
    DeviceModes();
    void begin(MotionCapture motionCapture, InternalMemoryManager memoryManager, ScalesController scalesController, BleMidi bleMidi);
    void execute();
    void onSelectionMode();
    void onSetupMode();
    void onSetupStart();
    void onInstrumentMode();
    void onInstrumentStart();
};

#endif // DEVICE_MODES_HPP