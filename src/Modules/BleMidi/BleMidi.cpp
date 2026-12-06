#include "BleMidi.hpp"
#include <BLEMidi.h>
#include <Arduino.h>

const int MIDI_CHANNEL = 0;
const int NOTE_VELOCITY = 120;
const int CC_EXPRESSION = 11;
const int CC_ALL_SOUND_OFF = 120;
const int CC_ALL_NOTES_OFF = 123;

#ifdef ARDUINO_ARCH_ESP32
#include <BLEDevice.h>

static volatile int lastDisconnectReason = -1;
static volatile int connIntervalUnits = -1;
static volatile int connLatency = -1;
static volatile int connTimeoutUnits = -1;

static void onGattsEvent(esp_gatts_cb_event_t event, esp_gatt_if_t, esp_ble_gatts_cb_param_t* param) {
  if (event == ESP_GATTS_DISCONNECT_EVT) {
    lastDisconnectReason = param->disconnect.reason;
  }
}

static void onGapEvent(esp_gap_ble_cb_event_t event, esp_ble_gap_cb_param_t* param) {
  if (event == ESP_GAP_BLE_UPDATE_CONN_PARAMS_EVT) {
    connIntervalUnits = param->update_conn_params.conn_int;
    connLatency = param->update_conn_params.latency;
    connTimeoutUnits = param->update_conn_params.timeout;
  }
}

static void logBle(const char* event, unsigned long maxGapMs) {
  Serial.println("[BLE] " + String(event) + " t=" + String(millis()) + " freeHeap=" + String(ESP.getFreeHeap()) + " minFreeHeap=" + String(ESP.getMinFreeHeap()) + " maxLoopGapMs=" + String(maxGapMs)
    + " disconnectReason=0x" + String((int)lastDisconnectReason, HEX)
    + " connInterval=" + String(connIntervalUnits * 1.25) + "ms latency=" + String((int)connLatency) + " timeout=" + String(connTimeoutUnits * 10) + "ms");
}
#else
static void logBle(const char*, unsigned long) {}
#endif

static unsigned long lastCallMs = 0;
static unsigned long maxGapMs = 0;

static int scaleExpression(int expression, int floor) {
  return floor + (expression * (127 - floor)) / 127;
}

BleMidi::BleMidi() {

}

bool BleMidi::isConnected()
{
  return BLEMidiServer.isConnected();    
}

void BleMidi::startBleMidiConection()
{
  BLEMidiServer.begin(DEVICE_NAME);
#ifdef ARDUINO_ARCH_ESP32
  BLEDevice::setCustomGattsHandler(onGattsEvent);
  BLEDevice::setCustomGapHandler(onGapEvent);
#endif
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
  int expressionCc = scaleExpression(expression, EXPRESSION_CC_FLOOR);
  if (!expressionSent || expressionCc != lastExpression) {
    sendExpression(expressionCc, nowMs);
  }
  BLEMidiServer.noteOn(MIDI_CHANNEL, note, scaleExpression(expression, VELOCITY_FLOOR));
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
  unsigned long callMs = millis();
  if (lastCallMs != 0 && callMs - lastCallMs > maxGapMs) maxGapMs = callMs - lastCallMs;
  lastCallMs = callMs;

  bool connected = BLEMidiServer.isConnected();
  if (connected != wasConnected) {
    logBle(connected ? "CONNECTED" : "DISCONNECTED", maxGapMs);
    maxGapMs = 0;
    wasConnected = connected;
    if (connected) onConnected();
    else resetState();
  }
  if (!connected) return;

  unsigned long nowMs = millis();

  int expression = constrain(motionData.ccParameters.expresion, 0, 127);
  int expressionCc = scaleExpression(expression, EXPRESSION_CC_FLOOR);
  if (activeNote != -1 &&
      (!expressionSent || abs(expressionCc - lastExpression) >= EXPRESSION_MIN_STEP) &&
      (!expressionSent || nowMs - lastExpressionMs >= EXPRESSION_INTERVAL_MS)) {
    sendExpression(expressionCc, nowMs);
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
