#ifndef INTERNAL_MEMORY_MANAGER_HPP
#define INTERNAL_MEMORY_MANAGER_HPP
#include <EEPROM.h>

#define NOTE_MIN_RANGE_INDEX 0
#define NOTE_MIN_RANGE_SIZE 4 // float
#define NOTE_MAX_RANGE_INDEX 4
#define NOTE_MAX_RANGE_SIZE 4 // float
#define EXPRESSION_MIN_RANGE_INDEX 8
#define EXPRESSION_MIN_RANGE_SIZE 4 // float
#define EXPRESSION_MAX_RANGE_INDEX 12
#define EXPRESSION_MAX_RANGE_SIZE 4 // float
#define SCALES_RANGE_INDEX 16
#define SCALES_RANGE_SIZE 60 // char[60] 3 scales with 5 notes each one separated finished on -1
#define EEPROM_SIZE 76

class InternalMemoryManager {
  private:
    // Defaults match GyroNoteSelector/ExpressionSelector's own defaults, so
    // behavior is unchanged until the app writes a custom range.
    float minNoteRange = 0;
    float maxNoteRange = 120;
    float minExpressionRange = -15;
    float maxExpressionRange = 20;
    int scales[SCALES_RANGE_SIZE];

    void writeDefaultsIfEmpty();

  public:
    InternalMemoryManager();
    void begin();

    void updateVariables(); // method to update instance variables from memory

    // getters
    float getMinNoteRange();
    float getMaxNoteRange();
    float getMinExpressionRange();
    float getMaxExpressionRange();
    int* getScales();

    // Memory read and write
    void writeMinNoteRange(float value);
    void writeMaxNoteRange(float value);
    void writeMinExpressionRange(float value);
    void writeMaxExpressionRange(float value);
    void writeScalesRange(const int* scales, size_t count);
    float readMinNoteRange();
    float readMaxNoteRange();
    float readMinExpressionRange();
    float readMaxExpressionRange();
    void readScalesRange(int* buffer, size_t maxCount);
};

#endif // INTERNAL_MEMORY_MANAGER_HPP
