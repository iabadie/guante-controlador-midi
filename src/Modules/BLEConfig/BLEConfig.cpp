#include "BLEConfig.hpp"
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include <sstream>
#include <vector>
#include <string>

BLECharacteristic* pCharScalesRead = nullptr;
BLECharacteristic* pCharNoteRangeRead = nullptr;
BLECharacteristic* pCharNoteLiveRead = nullptr;
BLECharacteristic* pCharExpressionRangeRead = nullptr;
BLECharacteristic* pCharExpressionLiveRead = nullptr;
InternalMemoryManager* memoryManager;

// HELPER
// Call delete when using this method
int* stringToIntArray(const std::string& input, size_t& outCount) {
  std::stringstream ss(input);
  std::vector<int> numbers;
  int num;

  while (ss >> num) {
    numbers.push_back(num);
  }

  outCount = numbers.size();
  int* arr = new int[outCount];
  for (size_t i = 0; i < outCount; ++i) {
    arr[i] = numbers[i];
  }

  return arr;
}

class WriteCallbackScales : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pChar) {
    std::string value = pChar->getValue();
    if (!(pChar->getUUID().equals(BLEUUID(CHAR_UUID_SCALES_WRITE)))) return;
    if (value.empty()) return;
    Serial.println("OnWrite Scales callback triggered");
    size_t count = 0;
    int* values = stringToIntArray(value, count);
    memoryManager->writeScalesRange(values, count);
    delete[] values;
    Serial.print("Escalas actualizadas: "); Serial.println(value.c_str());
  }
};

class WriteCallbackNoteRange : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pChar) {
    std::string value = pChar->getValue();
    if (!(pChar->getUUID().equals(BLEUUID(CHAR_UUID_NOTE_RANGE_WRITE)))) return;
    if (value.empty()) return;
    Serial.println("OnWrite Note range callback triggered");
    size_t pos = value.find(' ');
    std::string minVal = value.substr(0, pos);
    std::string maxVal = value.substr(pos + 1);
    memoryManager->writeMinNoteRange(atof(minVal.c_str()));
    memoryManager->writeMaxNoteRange(atof(maxVal.c_str()));
    Serial.print("Rango de nota actualizado: ");
    Serial.print(minVal.c_str());
    Serial.print(" - ");
    Serial.println(maxVal.c_str());
  }
};

class WriteCallbackExpressionRange : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pChar) {
    std::string value = pChar->getValue();
    if (!(pChar->getUUID().equals(BLEUUID(CHAR_UUID_EXPRESSION_RANGE_WRITE)))) return;
    if (value.empty()) return;
    Serial.println("OnWrite Expression range callback triggered");
    size_t pos = value.find(' ');
    std::string minVal = value.substr(0, pos);
    std::string maxVal = value.substr(pos + 1);
    memoryManager->writeMinExpressionRange(atof(minVal.c_str()));
    memoryManager->writeMaxExpressionRange(atof(maxVal.c_str()));
    Serial.print("Rango de expresividad actualizado: ");
    Serial.print(minVal.c_str());
    Serial.print(" - ");
    Serial.println(maxVal.c_str());
  }
};

BLEConfig::BLEConfig() {}

void BLEConfig::begin(InternalMemoryManager* internalMemoryManager) {
  Serial.println("INITIALIZING BLEConfig...");
  memoryManager = internalMemoryManager;

  BLEDevice::init("Hand Music Proto");

  BLEServer* pServer = BLEDevice::createServer();

  BLEService* pService = pServer->createService(BLEUUID(SERVICE_UUID), 30);

  Serial.println("Services created");

  // Scales characteristics

  BLECharacteristic* pCharScalesWrite = pService->createCharacteristic(
    CHAR_UUID_SCALES_WRITE,
    BLECharacteristic::PROPERTY_WRITE
  );
  pCharScalesWrite->setCallbacks(new WriteCallbackScales());

  pCharScalesRead = pService->createCharacteristic(
    CHAR_UUID_SCALES_READ,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
  );
  BLE2902* descScales = new BLE2902();
  descScales->setNotifications(true);
  pCharScalesRead->addDescriptor(descScales);
  Serial.println("Scales Chars created");

  // Note range + live value characteristics

  BLECharacteristic* pCharNoteRangeWrite = pService->createCharacteristic(
    CHAR_UUID_NOTE_RANGE_WRITE,
    BLECharacteristic::PROPERTY_WRITE
  );
  pCharNoteRangeWrite->setCallbacks(new WriteCallbackNoteRange());

  pCharNoteRangeRead = pService->createCharacteristic(
    CHAR_UUID_NOTE_RANGE_READ,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
  );
  BLE2902* descNoteRange = new BLE2902();
  descNoteRange->setNotifications(true);
  pCharNoteRangeRead->addDescriptor(descNoteRange);

  pCharNoteLiveRead = pService->createCharacteristic(
    CHAR_UUID_NOTE_LIVE_READ,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
  );
  BLE2902* descNoteLive = new BLE2902();
  descNoteLive->setNotifications(true);
  pCharNoteLiveRead->addDescriptor(descNoteLive);
  Serial.println("Note range/live Chars created");

  // Expression range + live value characteristics

  BLECharacteristic* pCharExpressionRangeWrite = pService->createCharacteristic(
    CHAR_UUID_EXPRESSION_RANGE_WRITE,
    BLECharacteristic::PROPERTY_WRITE
  );
  pCharExpressionRangeWrite->setCallbacks(new WriteCallbackExpressionRange());

  pCharExpressionRangeRead = pService->createCharacteristic(
    CHAR_UUID_EXPRESSION_RANGE_READ,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
  );
  BLE2902* descExpressionRange = new BLE2902();
  descExpressionRange->setNotifications(true);
  pCharExpressionRangeRead->addDescriptor(descExpressionRange);

  pCharExpressionLiveRead = pService->createCharacteristic(
    CHAR_UUID_EXPRESSION_LIVE_READ,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
  );
  BLE2902* descExpressionLive = new BLE2902();
  descExpressionLive->setNotifications(true);
  pCharExpressionLiveRead->addDescriptor(descExpressionLive);
  Serial.println("Expression range/live Chars created");

  pService->start();
  Serial.print("Service started with UUID: "); Serial.println(pService->getUUID().toString().c_str());

  BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();

  pAdvertising->addServiceUUID(SERVICE_UUID);

  pAdvertising->start();
  Serial.print("Advertising started with UUID: "); Serial.println(SERVICE_UUID);

  Serial.println("BLEConfig INITIALIZED");
}

void BLEConfig::notifyScales(const char* value) {
  if (pCharScalesRead) {
    pCharScalesRead->setValue(value);
    pCharScalesRead->notify();
  }
}

void BLEConfig::notifyNoteRange(const char* value) {
  if (pCharNoteRangeRead) {
    pCharNoteRangeRead->setValue(value);
    pCharNoteRangeRead->notify();
  }
}

void BLEConfig::notifyNoteLiveValue(const char* value) {
  if (pCharNoteLiveRead) {
    pCharNoteLiveRead->setValue(value);
    pCharNoteLiveRead->notify();
  }
}

void BLEConfig::notifyExpressionRange(const char* value) {
  if (pCharExpressionRangeRead) {
    pCharExpressionRangeRead->setValue(value);
    pCharExpressionRangeRead->notify();
  }
}

void BLEConfig::notifyExpressionLiveValue(const char* value) {
  if (pCharExpressionLiveRead) {
    pCharExpressionLiveRead->setValue(value);
    pCharExpressionLiveRead->notify();
  }
}
