#ifndef MOTION_CAPTURE_HPP
#define MOTION_CAPTURE_HPP
#include "Modules/Models/MotionData.hpp"

class MotionCapture {
  public:
    bool lastSwitchState;

    MotionCapture();
    void setupCaptureRange();
    void initializeMotionCapture();
    float calculateDistance();
    float calculateRotation();
    MotionDataResult createMotionDataResult(float angle, float distance);
};

#endif // MOTION_CAPTURE_HPP