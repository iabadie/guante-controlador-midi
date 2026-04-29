#include "VolumeController.hpp"

// PINOUT
const int FLEX = 34;

VolumeController::VolumeController(){
  pinMode(FLEX, INPUT);
}

void VolumeController::setup(InternalMemoryManager internalMemoryManager) {
  memoryManager = internalMemoryManager;
  update_variables();
}

void VolumeController::update_variables() {
  minVolumeRange = memoryManager.getMinVolumeRange();
  maxVolumeRange = memoryManager.getMaxVolumeRange();
}

int VolumeController::getVolumeMeasure() {
  float fle = analogRead(FLEX);
  float voltage = (fle / 4095.0) * 3.3;
  int result = voltage * 100;
  return result;
}

int VolumeController::getCurrentVolume() {
  update_variables();
  int result = getVolumeMeasure();
  int volume = (int) map(result, minVolumeRange, maxVolumeRange, 0, 127); // Values mapped on midi range
  volume = constrain(volume, 0, 127);
  return volume;
}
