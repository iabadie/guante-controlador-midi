#ifndef INTERNAL_MEMORY_MANAGER_HPP
#define INTERNAL_MEMORY_MANAGER_HPP
#include <EEPROM.h>

#define ROTATION_MIN_RANGE_INDEX 0
#define ROTATION_MIN_RANGE_SIZE 4 // float
#define ROTATION_MAX_RANGE_INDEX 4
#define ROTATION_MAX_RANGE_SIZE 4 // float
#define DISTANCE_RANGE_INDEX 8
#define DISTANCE_RANGE_SIZE 4 // float
#define SCALES_RANGE_INDEX 12
#define SCALES_RANGE_SIZE 60 // char[60] 3 scales with 5 notes each one separated finished on -1
#define EEPROM_SIZE 124

class InternalMemoryManager {
  private:
    float minRange;
    float maxRange;
    float distance;
    int scales[SCALES_RANGE_SIZE];

  public:


    InternalMemoryManager();
    void begin();

    void updateVariables(); // method to update instance variables from memory

    // getters
    float getMinRange();
    float getMaxRange();
    float getDistance();
    int* getScales();

    // Memory read and write
    void writeMinRange(float value);
    void writeMaxRange(float value);
    void writeDistanceRange(float value);
    void writeScalesRange(const int* scales, size_t count);
    float readMinRange();
    float readMaxRange();
    float readDistanceRange();
    void readScalesRange(int* buffer, size_t maxCount);
};

#endif // INTERNAL_MEMORY_MANAGER_HPP