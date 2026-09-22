#ifndef HALL_SENSOR_CAPTURE_HPP
#define HALL_SENSOR_CAPTURE_HPP

#include "ISensorCapture.hpp"

// Reads a Hall-effect sensor. Kept in the project as a live example of
// swapping the physical capture behind a Selector: anywhere a
// TouchSensorCapture is used through ISensorCapture, a HallSensorCapture
// can be used instead without changing the Selector/Controller code.
class HallSensorCapture : public ISensorCapture {
  public:
    int selectedPort = -1;
    int id = 0;
    int filteredValue = 0;

    HallSensorCapture(int readPort, int newId);
    int GetSensorValue() override;
};

#endif // HALL_SENSOR_CAPTURE_HPP
