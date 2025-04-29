#include "BleMidi.hpp"
#include <BLEMidi.h>

BleMidi::BleMidi() {

}

bool BleMidi::isConnected()
{
  return BLEMidiServer.isConnected();    
}

void BleMidi::startBleMidiConection()
{
  BLEMidiServer.begin(DEVICE_NAME);    
}

void BleMidi::sendNote(MotionDataResult motionData) {
  if (!BLEMidiServer.isConnected()) return;
  if (!motionData.switchOn) {
    BLEMidiServer.noteOff(0, lastNoteSent, 120);
    isSending = false;
    return;
  }
  if (isSending && lastNoteSent == motionData.note) return;
  isSending = true;
  Serial.println("Note Code sent: " + String(motionData.note));
  BLEMidiServer.noteOff(0, lastNoteSent, 120);
  BLEMidiServer.noteOn(0, motionData.note, 120);
  lastNoteSent = motionData.note;
}
