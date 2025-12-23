#ifndef MOTION_CAPTURE_HPP
#define MOTION_CAPTURE_HPP
class MotionCapture {
  public:
    float minAngleRange = -20;
    float maxAngleRange = 20;
    bool lastSwitchState;

    MotionCapture();
    void setup();
    void initializeMotionCapture();
    float calculateDistance();
    float calculateRotation();
};

#endif // MOTION_CAPTURE_HPP