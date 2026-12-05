#include "BleMidi.hpp"
#include <BLEMidi.h>
#include <Arduino.h>

const int MIDI_CHANNEL = 0;
const int NOTE_VELOCITY = 120;
const int CC_EXPRESSION = 11;
const int CC_ALL_SOUND_OFF = 120;
const int CC_ALL_NOTES_OFF = 123;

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

void BleMidi::sendExpression(int value, unsigned long nowMs) {
  BLEMidiServer.controlChange(MIDI_CHANNEL, CC_EXPRESSION, value);
  lastExpression = value;
  expressionSent = true;
  lastExpressionMs = nowMs;
}

void BleMidi::startNote(int note, int expression, unsigned long nowMs) {
  if (activeNote != -1) {
    BLEMidiServer.noteOff(MIDI_CHANNEL, activeNote, NOTE_VELOCITY);
  }
  if (!expressionSent || expression != lastExpression) {
    sendExpression(expression, nowMs);
  }
  BLEMidiServer.noteOn(MIDI_CHANNEL, note, NOTE_VELOCITY);
  activeNote = note;
  cleanupPending = false;
}

void BleMidi::stopNote(unsigned long nowMs) {
  if (activeNote == -1) return;
  BLEMidiServer.noteOff(MIDI_CHANNEL, activeNote, NOTE_VELOCITY);
  lastStoppedNote = activeNote;
  activeNote = -1;
  cleanupPending = true;
  silenceSinceMs = nowMs;
}

void BleMidi::resetState() {
  activeNote = -1;
  noteTicked = false;
  expressionSent = false;
  lastExpression = -1;
  cleanupPending = false;
  lastStoppedNote = -1;
}

void BleMidi::onConnected() {
  BLEMidiServer.controlChange(MIDI_CHANNEL, CC_ALL_SOUND_OFF, 0);
  BLEMidiServer.controlChange(MIDI_CHANNEL, CC_ALL_NOTES_OFF, 0);
  resetState();
}

void BleMidi::sendNote(MotionDataResult motionData) {
  bool connected = BLEMidiServer.isConnected();
  if (connected != wasConnected) {
    wasConnected = connected;
    if (connected) onConnected();
    else resetState();
  }
  if (!connected) return;

  unsigned long nowMs = millis();

  int expression = constrain(motionData.ccParameters.expresion, 0, 127);
  if ((!expressionSent || expression != lastExpression) &&
      (!expressionSent || nowMs - lastExpressionMs >= EXPRESSION_INTERVAL_MS)) {
    sendExpression(expression, nowMs);
  }

  if (noteTicked && nowMs - lastNoteMs < NOTE_INTERVAL_MS) return;
  noteTicked = true;
  lastNoteMs = nowMs;

  bool wantNote = motionData.opParameters.sendNote && motionData.note >= 0 && motionData.note <= 127;

  if (motionData.ccParameters.sustain) {
    if (activeNote == -1 && wantNote) {
      startNote(motionData.note, expression, nowMs);
    }
  } else if (wantNote) {
    if (motionData.note != activeNote) {
      startNote(motionData.note, expression, nowMs);
    }
  } else {
    stopNote(nowMs);
  }

  if (activeNote == -1 && cleanupPending && nowMs - silenceSinceMs >= SILENCE_CLEANUP_MS) {
    BLEMidiServer.noteOff(MIDI_CHANNEL, lastStoppedNote, NOTE_VELOCITY);
    BLEMidiServer.controlChange(MIDI_CHANNEL, CC_ALL_NOTES_OFF, 0);
    cleanupPending = false;
  }
}
