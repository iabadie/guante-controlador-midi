#ifndef INTERNAL_MEMORY_MANAGER_HPP
#define INTERNAL_MEMORY_MANAGER_HPP
#include <EEPROM.h>

#define ROTATION_MIN_RANGE_INDEX 0
#define ROTATION_MIN_RANGE_SIZE 4 // float
#define ROTATION_MAX_RANGE_INDEX 4
#define ROTATION_MAX_RANGE_SIZE 4 // float
#define VOLUME_MIN_RANGE_INDEX 8
#define VOLUME_MIN_RANGE_SIZE 4 // float
#define VOLUME_MAX_RANGE_INDEX 12
#define VOLUME_MAX_RANGE_SIZE 4 // float
#define SUSTAIN_ACTIVE_INDEX 16
#define SUSTAIN_ACTIVE_SIZE 1 // bool
#define SCALE_SWITCH_ACTIVE_INDEX 17
#define SCALE_SWITCH_ACTIVE_SIZE 1 // bool
#define SCALES_RANGE_INDEX 18
#define SCALES_RANGE_SIZE 60 // char[60] 3 scales with 5 notes each one separated finished on -1
#define EEPROM_SIZE 124

class InternalMemoryManager {
  private:
    float minScaleRange = -50;
    float maxScaleRange = 50;
    float minVolumeRange = 30;
    float maxVolumeRange = 120;
    bool sustainActive = true;
    bool scaleSwitchActive = true;
    int scales[SCALES_RANGE_SIZE];

  public:
    InternalMemoryManager();
    void begin();

    void updateVariables(); // method to update instance variables from memory

    // getters
    float getMinScaleRange();
    float getMaxScaleRange();
    float getMinVolumeRange();
    float getMaxVolumeRange();
    bool getSustainActive();
    bool getScaleSwitchActive();
    int* getScales();

    // Memory read and write
    void writeMinScaleRange(float value);
    void writeMaxScaleRange(float value);
    void writeMinVolumeRange(float value);
    void writeMaxVolumeRange(float value);
    void writeScalesRange(const int* scales, size_t count);
    void writeSustainActive(bool value);
    void writeScaleSwitchActive(bool value);
    float readMinScaleRange();
    float readMaxScaleRange();
    float readMinVolumeRange();
    float readMaxVolumeRange();
    bool readSustainActive();
    bool readScaleSwitchActive();
    void readScalesRange(int* buffer, size_t maxCount);
};

#endif // INTERNAL_MEMORY_MANAGER_HPP