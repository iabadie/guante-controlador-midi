#include "Modules/internalMemoryManager/InternalMemoryManager.hpp"
// Definiciones de UUIDs            
#define SERVICE_UUID               "d0010000-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_SCALE            "d0010001-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_SCALE_RANGE      "d0010002-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_ROTATION_MEAS    "d0011001-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_DISTANCE_MEAS     "d0011002-b5a3-f393-e0a9-e50e24dcca9e"

class BLEConfig {
    private:
      // Variables accesibles desde fuera
      char* scaleValue;
      char* scaleRangeValue;
      char* minRotationValue;
      char* maxRotationValue;
    
    public:
      BLEConfig();
      void begin(InternalMemoryManager* interalMemoryManager);
      void notifyRotation(const char* value);
      void notifyDistance(const char* value);
};
