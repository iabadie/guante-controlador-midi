#ifndef MOTION_CAPTURE_HPP
#define MOTION_CAPTURE_HPP
class MotionCapture {
  public:
    MotionCapture();
    void initializeMotionCapture();
    float calculateRotation();
    bool isShaking();
    bool isSustain();
    float getAngleX();
    float getAngleY();
};

#endif // MOTION_CAPTURE_HPP
