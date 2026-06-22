#ifndef HALL_SENSOR_CAPTURE_HPP
#define HALL_SENSOR_CAPTURE_HPP

#define HALL_PORT_32 32
#define HALL_PORT_33 33
#define HALL_PORT_34 34
#define HALL_PORT_35 35
#define HALL_PORT_36 36
#define LOW_READ_VALUE 800
#define HIGH_READ_VALUE 1800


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