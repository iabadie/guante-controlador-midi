#ifndef TOUCH_SENSOR_CAPTURE_HPP
#define TOUCH_SENSOR_CAPTURE_HPP

class TouchSensorCapture {
  public:
    int selectedPort = -1;
    int id = 0;
    int filteredValue = 0;

    TouchSensorCapture(int readPort, int newId);
    virtual ~TouchSensorCapture() = default;
    virtual int GetSensorValue();
};

#endif // TOUCH_SENSOR_CAPTURE_HPP