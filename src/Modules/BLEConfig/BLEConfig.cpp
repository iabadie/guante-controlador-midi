#include "BLEConfig.hpp"
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include <sstream>
#include <vector>
#include <string>

BLECharacteristic* pCharRotation = nullptr;
BLECharacteristic* pCharDistance = nullptr;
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

class WriteCallback : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pChar) {
    Serial.println("OnWrite callback triggered");
    std::string value = pChar->getValue();

    if (pChar->getUUID().toString() == CHAR_UUID_DISTANCE_MEAS) {
      memoryManager->writeDistanceRange(atof(value.c_str()));
      Serial.print("Rango de distancia actualizado: "); Serial.println(value.c_str());
    }
    else if (pChar->getUUID().toString() == CHAR_UUID_ROTATION_MEAS) {
      size_t pos = value.find(' ');
      std::string minRot = value.substr(0, pos);
      std::string maxRot = value.substr(pos + 1);
      memoryManager->writeMinRange(atof(minRot.c_str()));
      memoryManager->writeMaxRange(atof(maxRot.c_str()));
      Serial.print("Rango de rotación mínimo actualizado: "); Serial.println(minRot.c_str());
      Serial.print("Rango de rotación máximo actualizado: "); Serial.println(maxRot.c_str());
    } else if (pChar->getUUID().toString() == CHAR_UUID_SCALE_RANGE) {
      int myScales[] = {12, 45, 90, 100};
      size_t count = 0;
      int* values = stringToIntArray(value, count);
      memoryManager->writeScalesRange(values, count);
      delete[] values;
      Serial.print("Rango de escala actualizado: "); Serial.println(value.c_str());
    }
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
    // Writeable and Readable Characteristics
    
    BLECharacteristic* pCharScaleRange = pService->createCharacteristic(
    CHAR_UUID_SCALE_RANGE,
    BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_READ
  );
  
  pCharScaleRange->setCallbacks(new WriteCallback());
  Serial.println("Scale Range Char created");
  
  
  // Características de notificación
  
  pCharRotation = pService->createCharacteristic(
    CHAR_UUID_ROTATION_MEAS,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
  );
  pCharRotation->addDescriptor(new BLE2902());

  pCharRotation->setCallbacks(new WriteCallback());
  Serial.println("Rotation Char created");
  
  pCharDistance = pService->createCharacteristic(
    CHAR_UUID_DISTANCE_MEAS,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
  );
  pCharDistance->addDescriptor(new BLE2902());
  pCharDistance->setCallbacks(new WriteCallback());

  Serial.println("Distance Char created");

  
  pService->start();
  Serial.print("Service started with UUID: "); Serial.println(pService->getUUID().toString().c_str());
  
  BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();
  
  pAdvertising->addServiceUUID(SERVICE_UUID);
  
  pAdvertising->start();
  Serial.print("Advertising started with UUID: "); Serial.println(SERVICE_UUID);
  
  Serial.println("BLEConfig INITIALIZED");
}

void BLEConfig::notifyRotation(const char* value) {
  if (pCharRotation) {
    pCharRotation->setValue(value);
    pCharRotation->notify();
  }
}

void BLEConfig::notifyDistance(const char* value) {
  if (pCharDistance) {
    pCharDistance->setValue(value);
    pCharDistance->notify();
  }
}