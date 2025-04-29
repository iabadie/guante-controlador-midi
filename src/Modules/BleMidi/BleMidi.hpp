#include "Modules/Models/MotionData.hpp"
class BleMidi
{
  private:
    char* DEVICE_NAME = "BLE Instrument Test";
    float lastNoteSent = 0;
    bool isSending = false;

  public:
    BleMidi();
    bool isConnected();
    void startBleMidiConection();
    void sendNote(MotionDataResult motionData);
};
