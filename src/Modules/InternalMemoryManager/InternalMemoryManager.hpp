#ifndef INTERNAL_MEMORY_MANAGER_HPP
#define INTERNAL_MEMORY_MANAGER_HPP
#include <EEPROM.h>

#define ROTATION_MIN_RANGE_INDEX 0
#define ROTATION_MIN_RANGE_SIZE 4 // float
#define ROTATION_MAX_RANGE_INDEX 0
#define ROTATION_MAX_RANGE_SIZE 4 // float
#define DISTANCE_RANGE_INDEX 4
#define DISTANCE_RANGE_SIZE 4 // float
#define SCALES_RANGE_INDEX 8
#define SCALES_RANGE_SIZE 60 // char[60] 3 scales with 5 notes each one separated by '-'
#define EEPROM_SIZE 72

class InternalMemoryManager {
  private:

  public:
    InternalMemoryManager();
    void begin();
    void writeMinRange(float value);
    void writeMaxRange(float value);
    void writeDistanceRange(float value);
    void writeScalesRange(const char* scales);
    float readMinRange();
    float readMaxRange();
    float readDistanceRange();
    void readScalesRange(char* scales, size_t size);
};

#endif // INTERNAL_MEMORY_MANAGER_HPP