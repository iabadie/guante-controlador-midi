#ifndef BLE_MIDI_HPP
#define BLE_MIDI_HPP
#include "Modules/Models/MotionData.hpp"
class BleMidi
{
  private:
    char* DEVICE_NAME = "BLE Instrument Test";
    MotionDataResult lastDataSent = { 0, false, 0 }; // Initialize motion data with null values

  public:
    BleMidi();
    bool isConnected();
    void startBleMidiConection();
    void sendNote(MotionDataResult motionData);
};

#endif // BLE_MIDI_HPP