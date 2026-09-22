#ifndef TEST_FAKES_HPP
#define TEST_FAKES_HPP

#include "Modules/Capture/ISensorCapture.hpp"
#include "Modules/Capture/IMotionCapture.hpp"

// Test double for any single-value sensor (touch/hall/flex/...). Tests set
// `value` directly to simulate whatever the finger/sensor is doing.
class FakeSensorCapture : public ISensorCapture {
  public:
    int value = 0;
    int GetSensorValue() override { return value; }
};

// Test double for the gyroscope, so GyroNoteSelector/ExpressionSelector can
// be exercised without real I2C hardware.
class FakeMotionCapture : public IMotionCapture {
  public:
    float angleX = 0;
    float angleY = 0;
    float getAngleX() override { return angleX; }
    float getAngleY() override { return angleY; }
};

#endif // TEST_FAKES_HPP
