#ifndef BLE_MIDI_HPP
#define BLE_MIDI_HPP
#include "Modules/Models/MotionData.hpp"

class BleMidi
{
  public:
    static const unsigned long NOTE_INTERVAL_MS = 5;
    static const unsigned long EXPRESSION_INTERVAL_MS = 10;
    static const unsigned long SILENCE_CLEANUP_MS = 300;
    static const int EXPRESSION_MIN_STEP = 3;
    static const int EXPRESSION_CC_FLOOR = 32;
    static const int VELOCITY_FLOOR = 40;

  private:

    char* DEVICE_NAME = "BLE Instrument Test";

    bool wasConnected = false;
    int activeNote = -1;

    bool noteTicked = false;
    unsigned long lastNoteMs = 0;

    int lastExpression = -1;
    bool expressionSent = false;
    unsigned long lastExpressionMs = 0;

    bool cleanupPending = false;
    int lastStoppedNote = -1;
    unsigned long silenceSinceMs = 0;

    void sendExpression(int value, unsigned long nowMs);
    void startNote(int note, int expression, unsigned long nowMs);
    void stopNote(unsigned long nowMs);
    void resetState();
    void onConnected();

  public:
    BleMidi();
    bool isConnected();
    void startBleMidiConection();
    void sendNote(MotionDataResult motionData);
    int getActiveNote() const { return activeNote; }
};

#endif // BLE_MIDI_HPP
