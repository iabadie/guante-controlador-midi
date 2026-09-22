#ifndef TOUCH_SENSOR_CAPTURE_HPP
#define TOUCH_SENSOR_CAPTURE_HPP

#include "ISensorCapture.hpp"

class TouchSensorCapture : public ISensorCapture {
  public:
    int selectedPort = -1;
    int id = 0;

    TouchSensorCapture(int readPort, int newId);
    int GetSensorValue() override;
};

#endif // TOUCH_SENSOR_CAPTURE_HPP
