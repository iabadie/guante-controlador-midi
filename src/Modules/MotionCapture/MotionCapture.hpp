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
    int getNoteValue();
    bool isSustain();
};

#endif // MOTION_CAPTURE_HPP