#ifndef HALL_SENSOR_CAPTURE_HPP
#define HALL_SENSOR_CAPTURE_HPP

#define LOW_READ_VALUE 900
#define HIGH_READ_VALUE 1700


class HallSensorCapture {
  public:
    int selectedPort = -1;
    int id = 0;
    int filteredValue = 0;

    HallSensorCapture(int readPort, int newId);
    virtual ~HallSensorCapture() = default;
    virtual int GetSensorValue();
    virtual int GetSensorSection();
};

#endif // HALL_SENSOR_CAPTURE_HPP