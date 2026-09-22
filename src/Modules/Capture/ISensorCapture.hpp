#ifndef I_SENSOR_CAPTURE_HPP
#define I_SENSOR_CAPTURE_HPP

// Common interface for every peripheral that captures a single raw sensor
// reading.
class ISensorCapture {
  public:
    virtual ~ISensorCapture() = default;
    virtual int GetSensorValue() = 0;
};

#endif // I_SENSOR_CAPTURE_HPP
