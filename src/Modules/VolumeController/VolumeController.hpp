#ifndef VOLUME_CONTROLLER_HPP
#define VOLUME_CONTROLLER_HPP
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"

class VolumeController {
  private:
    float minVolumeRange = 30;
    float maxVolumeRange = 100;
    InternalMemoryManager memoryManager;
    
  public:
    VolumeController();
    /**
     * Setupo method should be called first to configurate the values to use from memory
     * 
     * @param internalMemoryManager 
     * @return * void 
     */
    void setup(InternalMemoryManager internalMemoryManager);
    int getCurrentVolume();
    int getVolumeMeasure();
    void update_variables();
};

#endif // VOLUME_CONTROLLER_HPP
