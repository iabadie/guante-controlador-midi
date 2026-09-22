#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"
// Definiciones de UUIDs            
#define SERVICE_UUID                  "d0010000-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_SCALE_RANGE         "d0010002-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_SCALE_RANGE_READ    "d0010012-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_ROTATION_MEAS       "d0011001-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_ROTATION_MEAS_READ  "d0011011-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_VOLUME_MEAS         "d0011002-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_VOLUME_MEAS_READ    "d0011012-b5a3-f393-e0a9-e50e24dcca9e"

class BLEConfig {
    private:
      char* scaleValue;
      char* scaleRangeValue;
      char* minRotationValue;
      char* maxRotationValue;
      char* minVolumeValue;
      char* maxVolumeValue;
    
    public:
      BLEConfig();
      void begin(InternalMemoryManager* interalMemoryManager);
      void notifyScalesRange(const char* value);
      void notifyRotation(const char* value);
      void notifyVolume(const char* value);
};
