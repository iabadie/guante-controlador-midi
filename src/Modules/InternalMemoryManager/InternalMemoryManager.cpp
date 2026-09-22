#include "InternalMemoryManager.hpp"
#include <EEPROM.h>

InternalMemoryManager::InternalMemoryManager() {}

void InternalMemoryManager::begin() {
  EEPROM.begin(EEPROM_SIZE);
  updateVariables();
}

// Update method
void InternalMemoryManager::updateVariables() {
  minScaleRange = readMinScaleRange();
  maxScaleRange = readMaxScaleRange();
  minVolumeRange = readMinVolumeRange();
  maxVolumeRange = readMaxVolumeRange();
  sustainActive = readSustainActive();
  scaleSwitchActive = readScaleSwitchActive();
  readScalesRange(scales, SCALES_RANGE_SIZE);
  // Serial.println("Scales array:");

  //   for (size_t i = 0; i < SCALES_RANGE_SIZE; ++i) {
  //       if (scales[i] == -1) break; // marcador de fin de cadena
  //       Serial.print(scales[i]);
  //       Serial.print(" ");
  //   }

  //   Serial.println(); // salto de línea al final
}

// Getters

float InternalMemoryManager::getMinScaleRange() {
  return minScaleRange;
}

float InternalMemoryManager::getMaxScaleRange() {
  return maxScaleRange;
}

float InternalMemoryManager::getMinVolumeRange() {
  return minVolumeRange;
}

float InternalMemoryManager::getMaxVolumeRange() {
  return maxVolumeRange;
}

bool InternalMemoryManager::getSustainActive() {
  return sustainActive;
}

bool InternalMemoryManager::getScaleSwitchActive() {
  return scaleSwitchActive;
}

int* InternalMemoryManager::getScales() {
  return scales;
}


// Memory methods

// writters
void InternalMemoryManager::writeMinScaleRange(float value) {
  EEPROM.put(ROTATION_MIN_RANGE_INDEX, value);
  EEPROM.commit();
  delay(50);
  updateVariables();
}

void InternalMemoryManager::writeMaxScaleRange(float value) {
  EEPROM.put(ROTATION_MAX_RANGE_INDEX, value);
  EEPROM.commit();
  delay(50);
  updateVariables();
}

void InternalMemoryManager::writeMaxVolumeRange(float value) {
  EEPROM.put(VOLUME_MAX_RANGE_INDEX, value);
  EEPROM.commit();
  delay(50);
  updateVariables();
}

void InternalMemoryManager::writeMinVolumeRange(float value) {
  EEPROM.put(VOLUME_MIN_RANGE_INDEX, value);
  EEPROM.commit();
  delay(50);
  updateVariables();
}

void InternalMemoryManager::writeSustainActive(bool value) {
  EEPROM.put(SUSTAIN_ACTIVE_INDEX, value);
  EEPROM.commit();
  delay(50);
  updateVariables();
}

void InternalMemoryManager::writeScaleSwitchActive(bool value) {
  EEPROM.put(SCALE_SWITCH_ACTIVE_INDEX, value);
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
float InternalMemoryManager::readMinScaleRange() {
  float value = -50;
  EEPROM.get(ROTATION_MIN_RANGE_INDEX, value);
  return value;
}

float InternalMemoryManager::readMaxScaleRange() {
  float value = 50;
  EEPROM.get(ROTATION_MAX_RANGE_INDEX, value);
  return value;
}

float InternalMemoryManager::readMinVolumeRange() {
  float value = 30;
  EEPROM.get(VOLUME_MIN_RANGE_INDEX, value);
  return value;
}

float InternalMemoryManager::readMaxVolumeRange() {
  float value = 120;
  EEPROM.get(VOLUME_MAX_RANGE_INDEX, value);
  return value;
}

bool InternalMemoryManager::readSustainActive() {
  bool value = true;
  EEPROM.get(SUSTAIN_ACTIVE_INDEX, value);
  return value;
}

bool InternalMemoryManager::readScaleSwitchActive() {
  bool value = true;
  EEPROM.get(SCALE_SWITCH_ACTIVE_INDEX, value);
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