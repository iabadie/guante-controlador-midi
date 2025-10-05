#include "InternalMemoryManager.hpp"
#include <EEPROM.h>

InternalMemoryManager::InternalMemoryManager() {}

void InternalMemoryManager::begin() {
  EEPROM.begin(EEPROM_SIZE);
  updateVariables();
}

// Update method
void InternalMemoryManager::updateVariables() {
  minRange = readMinRange();
  maxRange = readMaxRange();
  distance = readDistanceRange();
  readScalesRange(scales, SCALES_RANGE_SIZE);
  Serial.println("Scales array:");

    for (size_t i = 0; i < SCALES_RANGE_SIZE; ++i) {
        if (scales[i] == -1) break; // marcador de fin de cadena
        Serial.print(scales[i]);
        Serial.print(" ");
    }

    Serial.println(); // salto de línea al final
}

// Getters

float InternalMemoryManager::getMinRange() {
  return minRange;
}

float InternalMemoryManager::getMaxRange() {
  return maxRange;
}

float InternalMemoryManager::getDistance() {
  return distance;
}

int* InternalMemoryManager::getScales() {
  return scales;
}


// Memory methods

void InternalMemoryManager::writeMinRange(float value) {
  EEPROM.put(ROTATION_MIN_RANGE_INDEX, value);
  EEPROM.commit();
}

void InternalMemoryManager::writeMaxRange(float value) {
  EEPROM.put(ROTATION_MAX_RANGE_INDEX, value);
  EEPROM.commit();
}

void InternalMemoryManager::writeDistanceRange(float value) {
  EEPROM.put(DISTANCE_RANGE_INDEX, value);
  EEPROM.commit();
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
}

float InternalMemoryManager::readMinRange() {
  float value;
  EEPROM.get(ROTATION_MIN_RANGE_INDEX, value);
  Serial.println("ACA???");
  Serial.println(value);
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

void InternalMemoryManager::readScalesRange(int* buffer, size_t maxCount) {
  for (size_t i = 0; i < maxCount; ++i) {
    uint8_t low = EEPROM.read(SCALES_RANGE_INDEX + i * 2);
    uint8_t high = EEPROM.read(SCALES_RANGE_INDEX + i * 2 + 1);
    int value = (high << 8) | low;

    if (value == 0xFFFF || value == -1) { // this is for the chain end marker
      buffer[i] = -1;
      break;
    }

    buffer[i] = value;
  }
}