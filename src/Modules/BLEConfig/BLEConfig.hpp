#ifndef BLE_CONFIG_HPP
#define BLE_CONFIG_HPP
#include "Modules/InternalMemoryManager/InternalMemoryManager.hpp"
// Definiciones de UUIDs
#define SERVICE_UUID                     "d0010000-b5a3-f393-e0a9-e50e24dcca9e"

// Scales: 3 scales x 5 notes, configurable from the app
#define CHAR_UUID_SCALES_WRITE           "d0010002-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_SCALES_READ            "d0010012-b5a3-f393-e0a9-e50e24dcca9e"

// Note selector (gyro X axis): configurable range + live angle reading
#define CHAR_UUID_NOTE_RANGE_WRITE       "d0011001-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_NOTE_RANGE_READ        "d0011011-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_NOTE_LIVE_READ         "d0011021-b5a3-f393-e0a9-e50e24dcca9e"

// Expression selector (gyro Y axis): configurable range + live angle reading
#define CHAR_UUID_EXPRESSION_RANGE_WRITE "d0011002-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_EXPRESSION_RANGE_READ  "d0011012-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_EXPRESSION_LIVE_READ   "d0011022-b5a3-f393-e0a9-e50e24dcca9e"

class BLEConfig {
    public:
      BLEConfig();
      void begin(InternalMemoryManager* internalMemoryManager);
      void notifyScales(const char* value);
      void notifyNoteRange(const char* value);
      void notifyNoteLiveValue(const char* value);
      void notifyExpressionRange(const char* value);
      void notifyExpressionLiveValue(const char* value);
};

#endif // BLE_CONFIG_HPP
