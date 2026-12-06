#include <Arduino.h>
#include <esp_system.h>
#include "Modules/BleMidi/BleMidi.hpp"
#include "Modules/DeviceModes/DeviceModes.hpp"
#include "Modules/Capture/MotionCapture.hpp"
#include "Modules/Capture/TouchSensorCapture.hpp"
#include "Modules/Selectors/GyroNoteSelector.hpp"
#include "Modules/Selectors/ExpressionSelector.hpp"
#include "Modules/Selectors/ScaleSelector.hpp"
#include "Modules/Selectors/SustainSelector.hpp"
#include "Modules/Selectors/ScaleNoteSelector.hpp"
#include "Modules/Selectors/SetupGestureSelector.hpp"
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"
#include "Modules/Utils/Ports.hpp"

MotionCapture motionCapture = MotionCapture();
GyroNoteSelector gyroNoteSelector = GyroNoteSelector(motionCapture);
ExpressionSelector expressionSelector = ExpressionSelector(motionCapture);

// One finger per scale. To try a Hall sensor instead of a finger touch
// sensor, swap the type below (e.g. HallSensorCapture) - ScaleSelector only
// depends on ISensorCapture, so nothing else needs to change.
TouchSensorCapture scaleTouch1 = TouchSensorCapture(I4_PORT, 1);
TouchSensorCapture scaleTouch2 = TouchSensorCapture(I2_PORT, 2);
TouchSensorCapture scaleTouch3 = TouchSensorCapture(I3_PORT, 3);
ScaleSelector scaleSelector = ScaleSelector(&scaleTouch1, &scaleTouch2, &scaleTouch3);
// Active when 2 or more scale fingers are touching at once.
SustainSelector sustainSelector = SustainSelector(&scaleTouch1, &scaleTouch2, &scaleTouch3);
// Combines the gyroscope note-cell with the touch-selected scale into the actual MIDI note.
ScaleNoteSelector scaleNoteSelector = ScaleNoteSelector(gyroNoteSelector, scaleSelector);
// Boot gesture (all 3 scale fingers at once) to enter setup mode.
SetupGestureSelector setupGestureSelector = SetupGestureSelector(&scaleTouch1, &scaleTouch2, &scaleTouch3);

BleMidi blemidi = BleMidi();
DeviceModes deviceModes = DeviceModes();
InternalMemoryManager internalMemoryManager = InternalMemoryManager();


void setup() {
  Serial.begin(115200);
  Serial.println("[BOOT] reset reason=" + String((int)esp_reset_reason()) + " (1=poweron 3=sw 4=panic 5/6/7=watchdog 9=brownout)");
  internalMemoryManager.begin();
  deviceModes.begin(motionCapture, expressionSelector, sustainSelector, scaleNoteSelector, setupGestureSelector, internalMemoryManager, blemidi);
}

void loop() {
  deviceModes.execute();
}

