#ifndef MOTION_CAPTURE_HPP
#define MOTION_CAPTURE_HPP
class MotionCapture {
  public:
    MotionCapture();
    void setup();
    void initializeMotionCapture();
    float calculateRotation();
    bool isShaking();
    int getExpressionValue();
    bool isSustain();
};

#endif // MOTION_CAPTURE_HPP