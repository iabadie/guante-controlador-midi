#ifndef SCALES_CONTROLLER_HPP
#define SCALES_CONTROLLER_HPP
#include "Modules/Models/MotionData.hpp"
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"

class ScalesController {
  private:
    int currentCell = 0;                  // Current note playing
    int notesCount = 0;
    float minAngleRange = -40;
    float maxAngleRange = 40;
    bool sustainActiveOnTouch = true;
    bool scaleSwitchActiveOnTouch = true;
    int * scales;
    int currentSelectedScale = 0;   // from 0 to 2 (3 circular scales)
    bool sensorPressed = false;
    InternalMemoryManager memoryManager;

  public:
    ScalesController();
    /**
     * Setupo method should be called first to configurate the values to use from memory
     * 
     * @param internalMemoryManager 
     * @return * void 
     */
    void setup(InternalMemoryManager internalMemoryManager);
    int getCurrentScale();
    void checkCurrentScaleState();
    int getScaleNote(float receivedAngleData);
    int getScaleNote(int receivedSensorSection1, int receivedSensorSection2, int receivedSensorSection3);
    bool getSustainState();
    bool getScaleSwitchState();
    void updateVariables();
};

#endif // SCALES_CONTROLLER_HPP
