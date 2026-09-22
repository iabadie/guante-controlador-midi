#ifndef MOTION_CAPTURE_HPP
#define MOTION_CAPTURE_HPP
#include "IMotionCapture.hpp"

class MotionCapture : public IMotionCapture {
  public:
    MotionCapture();
    void initializeMotionCapture();
    float calculateRotation();
    bool isShaking();
    bool isSustain();
    float getAngleX() override;
    float getAngleY() override;
};

#endif // MOTION_CAPTURE_HPP
