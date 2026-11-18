#include "InternalMemoryManager.hpp"
#include <EEPROM.h>
#include <math.h>

const float DEFAULT_MIN_NOTE_RANGE = 0;
const float DEFAULT_MAX_NOTE_RANGE = 120;
const float DEFAULT_MIN_EXPRESSION_RANGE = -15;
const float DEFAULT_MAX_EXPRESSION_RANGE = 20;
const int DEFAULT_SCALES[] = {
  36, 38, 40, 41, 43,
  45, 46, 48, 50, 52,
  53, 55, 57, 58, 60
};
const size_t DEFAULT_SCALES_COUNT = sizeof(DEFAULT_SCALES) / sizeof(DEFAULT_SCALES[0]);

InternalMemoryManager::InternalMemoryManager() {
  for (int i = 0; i < SCALES_RANGE_SIZE; i++) {
    scales[i] = -1;
  }
}

void InternalMemoryManager::begin() {
  EEPROM.begin(EEPROM_SIZE);
  updateVariables();
  writeDefaultsIfEmpty();
}

void InternalMemoryManager::writeDefaultsIfEmpty() {
  if (isnan(minNoteRange)) writeMinNoteRange(DEFAULT_MIN_NOTE_RANGE);
  if (isnan(maxNoteRange)) writeMaxNoteRange(DEFAULT_MAX_NOTE_RANGE);
  if (isnan(minExpressionRange)) writeMinExpressionRange(DEFAULT_MIN_EXPRESSION_RANGE);
  if (isnan(maxExpressionRange)) writeMaxExpressionRange(DEFAULT_MAX_EXPRESSION_RANGE);
  if (scales[0] < 0) writeScalesRange(DEFAULT_SCALES, DEFAULT_SCALES_COUNT);
}

// Update method
void InternalMemoryManager::updateVariables() {
  minNoteRange = readMinNoteRange();
  maxNoteRange = readMaxNoteRange();
  minExpressionRange = readMinExpressionRange();
  maxExpressionRange = readMaxExpressionRange();
  readScalesRange(scales, SCALES_RANGE_SIZE);
}

// Getters

float InternalMemoryManager::getMinNoteRange() {
  return minNoteRange;
}

float InternalMemoryManager::getMaxNoteRange() {
  return maxNoteRange;
}

float InternalMemoryManager::getMinExpressionRange() {
  return minExpressionRange;
}

float InternalMemoryManager::getMaxExpressionRange() {
  return maxExpressionRange;
}

int* InternalMemoryManager::getScales() {
  return scales;
}


// Memory methods

// writters
void InternalMemoryManager::writeMinNoteRange(float value) {
  EEPROM.put(NOTE_MIN_RANGE_INDEX, value);
  EEPROM.commit();
  delay(50);
  updateVariables();
}

void InternalMemoryManager::writeMaxNoteRange(float value) {
  EEPROM.put(NOTE_MAX_RANGE_INDEX, value);
  EEPROM.commit();
  delay(50);
  updateVariables();
}

void InternalMemoryManager::writeMinExpressionRange(float value) {
  EEPROM.put(EXPRESSION_MIN_RANGE_INDEX, value);
  EEPROM.commit();
  delay(50);
  updateVariables();
}

void InternalMemoryManager::writeMaxExpressionRange(float value) {
  EEPROM.put(EXPRESSION_MAX_RANGE_INDEX, value);
  EEPROM.commit();
  delay(50);
  updateVariables();
}

void InternalMemoryManager::writeScalesRange(const int* scales, size_t count) {
  if (count > SCALES_RANGE_SIZE) count = SCALES_RANGE_SIZE;

  for (size_t i = 0; i < count; ++i) {
    int value = scales[i];
    EEPROM.write(SCALES_RANGE_INDEX + i * 2, value & 0xFF);
    EEPROM.write(SCALES_RANGE_INDEX + i * 2 + 1, (value >> 8) & 0xFF);
  }

  EEPROM.write(SCALES_RANGE_INDEX + count * 2, 0xFF);
  EEPROM.write(SCALES_RANGE_INDEX + count * 2 + 1, 0xFF); // Final -1 marker

  EEPROM.commit();
  delay(50);
  updateVariables();
}

// Readers
float InternalMemoryManager::readMinNoteRange() {
  float value = 0;
  EEPROM.get(NOTE_MIN_RANGE_INDEX, value);
  return value;
}

float InternalMemoryManager::readMaxNoteRange() {
  float value = 120;
  EEPROM.get(NOTE_MAX_RANGE_INDEX, value);
  return value;
}

float InternalMemoryManager::readMinExpressionRange() {
  float value = -15;
  EEPROM.get(EXPRESSION_MIN_RANGE_INDEX, value);
  return value;
}

float InternalMemoryManager::readMaxExpressionRange() {
  float value = 20;
  EEPROM.get(EXPRESSION_MAX_RANGE_INDEX, value);
  return value;
}

void InternalMemoryManager::readScalesRange(int* buffer, size_t maxCount) {
  for (size_t i = 0; i < maxCount; ++i) {
    uint8_t low = EEPROM.read(SCALES_RANGE_INDEX + i * 2);
    uint8_t high = EEPROM.read(SCALES_RANGE_INDEX + i * 2 + 1);

    int16_t value = (int16_t)((high << 8) | low);
    if (value == -1) {
      buffer[i] = -1;
      break;
    }

    buffer[i] = value;
  }
}
