#ifndef SCALES_CONTROLLER_HPP
#define SCALES_CONTROLLER_HPP
#include "Modules/Models/MotionData.hpp"
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"

class ScalesController {
  private:
    int currentCell = 0;                  // Current note index playing
    int currentSelectedScale = 0;         // Current scale index playing - from 0 to 2 (3 circular scales)
    int notesCount = 0;
    float minAngleRange = -40;
    float maxAngleRange = 40;
    bool sustainActiveOnTouch = true;
    bool scaleSwitchActiveOnTouch = true;
    int * scales;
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
    int getScaleNote(int scale1SelectorActive, int scale2SelectorActive, int scale3SelectorActive, int noteSelectorSensor);
    
    bool getSustainState();
    bool getScaleSwitchState();
    void updateVariables();
};

#endif // SCALES_CONTROLLER_HPP
