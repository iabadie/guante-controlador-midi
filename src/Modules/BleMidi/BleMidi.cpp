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

  // if (abs(lastDataSent.ccParameters.volume - motionData.ccParameters.volume) > 3) {
  //   BLEMidiServer.controlChange(MIDI_CHANNEL, 11, motionData.ccParameters.volume);
  // }

  // Expression is always sent.
  BLEMidiServer.controlChange(MIDI_CHANNEL, 11, motionData.ccParameters.expresion);

  // Sustain comparisons
  if (motionData.ccParameters.sustain) {
    if (!lastDataSent.ccParameters.sustain && motionData.note != -1) {
      lastDataSent = motionData;
      BLEMidiServer.noteOff(MIDI_CHANNEL, lastDataSent.note, 120);
      BLEMidiServer.noteOn(MIDI_CHANNEL, motionData.note, 120);
      // Serial.println("Note Code sent: " + String(motionData.note));
    }
    return;
  }

  // if no sustain send note changes
  // Serial.println("COMP: " + String(lastDataSent.note) + " " + String(motionData.note));
  if (lastDataSent.note != motionData.note) {
    BLEMidiServer.noteOff(MIDI_CHANNEL, lastDataSent.note, 120);
    BLEMidiServer.noteOn(MIDI_CHANNEL, motionData.note, 120);
    lastDataSent = motionData;
    // Serial.println("Note Code sent: " + String(motionData.note));
  };
}
