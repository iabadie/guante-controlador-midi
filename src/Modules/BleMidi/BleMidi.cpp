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

static unsigned long lastMidiSend = 0;
const unsigned long MIDI_INTERVAL_US = 5000; // 5ms

void BleMidi::sendNote(MotionDataResult motionData) {
  if (!BLEMidiServer.isConnected()) return;
  static unsigned long lastMidiSend = 0;
  const unsigned long MIDI_INTERVAL_US = 5000; // 5ms

  if (micros() - lastMidiSend < MIDI_INTERVAL_US) {
      return;
  }

  // Expression (CC 11, 0-127) is independent of note changes: send it
  // whenever it moves, even if the note stays the same.
  static int lastExpressionSent = -1;
  int expression = constrain(motionData.ccParameters.expresion, 0, 127);
  if (expression != lastExpressionSent) {
    BLEMidiServer.controlChange(MIDI_CHANNEL, 11, expression);
    lastExpressionSent = expression;
    lastMidiSend = micros();
  }

  if (motionData.note == lastDataSent.note && motionData.opParameters.sendNote == lastDataSent.opParameters.sendNote) {
      return;
  }
  lastMidiSend = micros();

  // if (abs(lastDataSent.ccParameters.volume - motionData.ccParameters.volume) > 3) {
  //   BLEMidiServer.controlChange(MIDI_CHANNEL, 11, motionData.ccParameters.volume);
  // }

  // Sustain comparisons
  if (motionData.ccParameters.sustain) {
    if (!lastDataSent.ccParameters.sustain && motionData.note != -1) {
      lastDataSent = motionData;
      BLEMidiServer.noteOn(MIDI_CHANNEL, motionData.note, 120);
      // Serial.println("Note Code sent: " + String(motionData.note));
    }
    return;
  }

  // if no sustain send note changes
  // Serial.println("COMP: " + String(lastDataSent.note) + " " + String(motionData.note));
  if (motionData.opParameters.sendNote) {
    if (motionData.note != lastDataSent.note || motionData.opParameters.sendNote != lastDataSent.opParameters.sendNote) {
      BLEMidiServer.noteOff(MIDI_CHANNEL, lastDataSent.note, 120);
      BLEMidiServer.noteOn(MIDI_CHANNEL, motionData.note, 120);
    }
    // Serial.println("Note Code sent: " + String(motionData.note));
  } else {
    BLEMidiServer.noteOff(MIDI_CHANNEL, lastDataSent.note, 120);
  };
  lastDataSent = motionData;
}
