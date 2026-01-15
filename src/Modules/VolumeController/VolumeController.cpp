#include "VolumeController.hpp"

// PINOUT
const int FLEX = 34;

VolumeController::VolumeController(){
  pinMode(FLEX, INPUT);
}

void VolumeController::setup(InternalMemoryManager internalMemoryManager) {
  minVolumeRange = internalMemoryManager.getMinVolumeRange();
  maxVolumeRange = internalMemoryManager.getMaxVolumeRange();
}

int VolumeController::getCurrentVolume() {
  // TODO - review this values
  float fle = analogRead(FLEX);
  float voltage = (fle / 4095.0) * 3.3;
  float result = voltage * 10;
  int volume = (int) map(result, minVolumeRange, maxVolumeRange, 0, 127); // Values mapped on midi range
  volume = constrain(volume, 0, 127);
  return voltage * 10;
}
