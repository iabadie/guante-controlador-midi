#ifndef NOTE_SELECTOR_SENSOR_HPP
#define NOTE_SELECTOR_SENSOR_HPP

#include "HallSensorCapture.hpp"

class NoteSelectorSensor : public HallSensorCapture {
  public:
    NoteSelectorSensor(int readPort, int newId);
    int GetSensorValue() override;
    int GetSensorSection() override;
};

#endif // NOTE_SELECTOR_SENSOR_HPP