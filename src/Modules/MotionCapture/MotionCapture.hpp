#include "Modules/Models/MotionData.hpp"

class MotionCapture {
  public:
    bool lastSwitchState;

    MotionCapture();
    void setupCaptureRange();
    void initializeMotionCapture();
    MotionDataResult calculateMotion();
    void test();
};
