#include "BLEConfig.hpp"
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include <sstream>
#include <vector>
#include <string>

BLECharacteristic* pCharScaleRangeRead = nullptr;
BLECharacteristic* pCharRotationRead = nullptr;
BLECharacteristic* pCharVolumeRead = nullptr;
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

class WriteCallbackScale : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pChar) {
    std::string value = pChar->getValue();
    if (!(pChar->getUUID().equals(BLEUUID(CHAR_UUID_SCALE_RANGE)))) return;
    if (value.empty()) return;
    Serial.println("OnWrite Scale callback triggered");
    size_t count = 0;
    int* values = stringToIntArray(value, count);
    memoryManager->writeScalesRange(values, count);
    delete[] values;
    Serial.print("Rango de escala actualizado: "); Serial.println(value.c_str());
  }
};

class WriteCallbackRotation : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pChar) {
    std::string value = pChar->getValue();
    if (!(pChar->getUUID().equals(BLEUUID(CHAR_UUID_ROTATION_MEAS)))) return;
    if (value.empty()) return;
    Serial.println("OnWrite  rotation callback triggered");
    size_t pos = value.find(' ');
    std::string minRot = value.substr(0, pos);
    std::string maxRot = value.substr(pos + 1);
    memoryManager->writeMinScaleRange(atof(minRot.c_str()));
    memoryManager->writeMaxScaleRange(atof(maxRot.c_str()));
    Serial.print("Rango de rotación actualizado: ");
    Serial.print(minRot.c_str());
    Serial.print(" - ");
    Serial.println(maxRot.c_str());
  }
};

class WriteCallbackVolume : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pChar) {
    std::string value = pChar->getValue();
    if (!(pChar->getUUID().equals(BLEUUID(CHAR_UUID_VOLUME_MEAS)))) return;
    if (value.empty()) return;
    Serial.println("OnWrite  volume callback triggered");
    size_t pos = value.find(' ');
    std::string minVol = value.substr(0, pos);
    std::string maxVol = value.substr(pos + 1);
    memoryManager->writeMinVolumeRange(atof(minVol.c_str()));
    memoryManager->writeMaxVolumeRange(atof(maxVol.c_str()));
    Serial.print("Rango de Volumen actualizado: ");
    Serial.print(minVol.c_str());
    Serial.print(" - ");
    Serial.println(maxVol.c_str());
  }
};

BLEConfig::BLEConfig() {}

void BLEConfig::begin(InternalMemoryManager* interalMemoryManager) {
  Serial.println("INITIALIZING BLEConfig...");
  memoryManager = interalMemoryManager;

  BLEDevice::init("Hand Music Proto");

  BLEServer* pServer = BLEDevice::createServer();

  BLEService* pService = pServer->createService(SERVICE_UUID);

  Serial.println("Services created");
  
  // Scale characteristics callbacks
  
  BLECharacteristic* pCharScaleRange = pService->createCharacteristic(
    CHAR_UUID_SCALE_RANGE,
    BLECharacteristic::PROPERTY_WRITE
  );
  pCharScaleRange->setCallbacks(new WriteCallbackScale());

  pCharScaleRangeRead = pService->createCharacteristic(
    CHAR_UUID_SCALE_RANGE_READ,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
  );
  BLE2902* descScaleRange = new BLE2902();
  descScaleRange->setNotifications(true);
  pCharScaleRangeRead->addDescriptor(descScaleRange);
  Serial.println("Scale Range Char created");
  
  
  // Rotation characteristics callbacks
  
  BLECharacteristic*  pCharRotation = pService->createCharacteristic(
    CHAR_UUID_ROTATION_MEAS,
    BLECharacteristic::PROPERTY_WRITE
  );
  pCharRotation->setCallbacks(new WriteCallbackRotation());

  pCharRotationRead = pService->createCharacteristic(
    CHAR_UUID_ROTATION_MEAS_READ,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
  );
  BLE2902* descRotation = new BLE2902();
  descRotation->setNotifications(true);
  pCharRotationRead->addDescriptor(descRotation);
  Serial.println("Rotation Char created");
  
  // Volume characteristics callbacks 
  BLECharacteristic* pCharVolume = pService->createCharacteristic(
    CHAR_UUID_VOLUME_MEAS,
    BLECharacteristic::PROPERTY_WRITE
  );
  pCharVolume->setCallbacks(new WriteCallbackVolume());

  pCharVolumeRead = pService->createCharacteristic(
    CHAR_UUID_VOLUME_MEAS_READ,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
  );
  BLE2902* descVolume = new BLE2902();
  descVolume->setNotifications(true);
  pCharVolumeRead->addDescriptor(descVolume);
  Serial.println("Volume Char created");

  
  pService->start();
  Serial.print("Service started with UUID: "); Serial.println(pService->getUUID().toString().c_str());
  
  BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();
  
  pAdvertising->addServiceUUID(SERVICE_UUID);
  
  pAdvertising->start();
  Serial.print("Advertising started with UUID: "); Serial.println(SERVICE_UUID);
  
  Serial.println("BLEConfig INITIALIZED");
}

void BLEConfig::notifyScalesRange(const char* value) {
  if (pCharScaleRangeRead) {
    pCharScaleRangeRead->setValue(value);
    pCharScaleRangeRead->notify();
  }
}

void BLEConfig::notifyRotation(const char* value) {
  if (pCharRotationRead) {
    pCharRotationRead->setValue(value);
    pCharRotationRead->notify();
  }
}

void BLEConfig::notifyVolume(const char* value) {
  if (pCharVolumeRead) {
    pCharVolumeRead->setValue(value);
    pCharVolumeRead->notify();
  }
}