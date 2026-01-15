#include "VolumeController.hpp"

// PINOUT
const int FLEX = 34;

VolumeController::VolumeController(){
  pinMode(FLEX, INPUT);
}

void VolumeController::setup(InternalMemoryManager internalMemoryManager) {
}

int VolumeController::getCurrentVolume() {
  // TODO - review this values
  float fle = analogRead(FLEX);
  float voltage = (fle / 4095.0) * 3.3;
  return voltage * 10;
}
