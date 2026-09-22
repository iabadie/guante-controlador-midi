#ifndef I_MOTION_CAPTURE_HPP
#define I_MOTION_CAPTURE_HPP

// Interface for the raw gyroscope angles that note/expression selectors
// depend on. MotionCapture implements this; tests can inject a fake
// instead, without needing real I2C hardware.
class IMotionCapture {
  public:
    virtual ~IMotionCapture() = default;
    virtual float getAngleX() = 0;
    virtual float getAngleY() = 0;
};

#endif // I_MOTION_CAPTURE_HPP
