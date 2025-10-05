#include "Modules/MotionCapture/MotionCapture.hpp"
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"

class DeviceModes {
  private:
    bool isOnSetup = false;
    bool isOnSelection = true;
    MotionCapture motionCapture;
    InternalMemoryManager memoryManager;

  public:
    DeviceModes();
    void begin(MotionCapture motionCapture, InternalMemoryManager memoryManager);
    void execute();
    void onSelectionMode();
    void onSetupMode();
    void onSetupStart();
    void onInstrumentMode();
    void onInstrumentStart();
};
