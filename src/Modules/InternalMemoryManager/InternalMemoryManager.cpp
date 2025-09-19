#include "InternalMemoryManager.hpp"
#include <EEPROM.h>

InternalMemoryManager::InternalMemoryManager() {}

void InternalMemoryManager::begin() {
  EEPROM.begin(EEPROM_SIZE);
}

void InternalMemoryManager::writeMinRange(float value) {
  EEPROM.write(ROTATION_MIN_RANGE_INDEX, value);
  EEPROM.commit();
}

void InternalMemoryManager::writeMaxRange(float value) {
  EEPROM.write(ROTATION_MAX_RANGE_INDEX, value);
  EEPROM.commit();
}

void InternalMemoryManager::writeDistanceRange(float value) {
  EEPROM.write(DISTANCE_RANGE_INDEX, value);
  EEPROM.commit();
}

void InternalMemoryManager::writeScalesRange(const char* scales) {
  for (size_t i = 0; i < SCALES_RANGE_SIZE && scales[i] != '\0'; ++i) {
    EEPROM.write(SCALES_RANGE_INDEX + i, scales[i]);
  }
  EEPROM.commit();
}

float InternalMemoryManager::readMinRange() {
  float value;
  EEPROM.get(ROTATION_MIN_RANGE_INDEX, value);
  return value;
}

float InternalMemoryManager::readMaxRange() {
  float value;
  EEPROM.get(ROTATION_MAX_RANGE_INDEX, value);
  return value;
}

float InternalMemoryManager::readDistanceRange() {
  float value;
  EEPROM.get(DISTANCE_RANGE_INDEX, value);
  return value;
}

void InternalMemoryManager::readScalesRange(char* scales, size_t size) {
  for (size_t i = 0; i < size - 1 && i < SCALES_RANGE_SIZE; ++i) {
    scales[i] = EEPROM.read(SCALES_RANGE_INDEX + i);
    if (scales[i] == '\0') break;
  }
  scales[size - 1] = '\0';
}