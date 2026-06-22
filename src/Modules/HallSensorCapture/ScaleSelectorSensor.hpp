#ifndef SCALE_SELECTOR_SENSOR_HPP
#define SCALE_SELECTOR_SENSOR_HPP

#include "HallSensorCapture.hpp"

class ScaleSelectorSensor : public HallSensorCapture {
  public:
    ScaleSelectorSensor(int readPort, int newId);
    int GetSensorValue() override;
    int GetSensorSection() override;
};

#endif // SCALE_SELECTOR_SENSOR_HPP