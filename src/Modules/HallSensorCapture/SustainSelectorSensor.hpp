#ifndef SUSTAIN_SELECTOR_SENSOR_HPP
#define SUSTAIN_SELECTOR_SENSOR_HPP

#include "HallSensorCapture.hpp"

class SustainSelectorSensor : public HallSensorCapture {
  public:
    SustainSelectorSensor(int readPort, int newId);
    int GetSensorValue() override;
    int GetSensorSection() override;
};

#endif // SUSTAIN_SELECTOR_SENSOR_HPP