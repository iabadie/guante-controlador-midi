#include "BleMidi.hpp"
#include <BLEMidi.h>

const int MIDI_CHANNEL = 0;

BleMidi::BleMidi() {

}

bool BleMidi::isConnected()
{
  return BLEMidiServer.isConnected();    
}

void turnOffNotes() {
  BLEMidiServer.controlChange(MIDI_CHANNEL, 123, 0);
}

void BleMidi::startBleMidiConection()
{
  BLEMidiServer.begin(DEVICE_NAME);   
  BLEMidiServer.setOnDisconnectCallback(turnOffNotes);
}

void BleMidi::sendNote(MotionDataResult motionData) {
  if (!BLEMidiServer.isConnected()) return;

  if (abs(lastDataSent.volume - motionData.volume) > 3) {
    BLEMidiServer.controlChange(MIDI_CHANNEL, 11, motionData.volume);
  }

  if (motionData.isSustain || lastDataSent.note == motionData.note) return;

  Serial.println("Note Code sent: " + String(motionData.note));
  BLEMidiServer.noteOff(MIDI_CHANNEL, lastDataSent.note, 120);
  BLEMidiServer.noteOn(MIDI_CHANNEL, motionData.note, 120);
  lastDataSent = motionData;
}
