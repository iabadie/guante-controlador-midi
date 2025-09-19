#include "BLEConfig.hpp"
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h>

BLECharacteristic* pCharRotation = nullptr;
BLECharacteristic* pCharDistance = nullptr;
InternalMemoryManager* memoryManager;

class WriteCallback : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pChar) {
    std::string value = pChar->getValue();

    if (pChar->getUUID().toString() == CHAR_UUID_DISTANCE_MEAS) {
      memoryManager->writeDistanceRange(atof(value.c_str()));
      Serial.print("Rango de distancia actualizado: "); Serial.println(value.c_str());
    }
    else if (pChar->getUUID().toString() == CHAR_UUID_ROTATION_MEAS) {
      size_t pos = value.find('-');
      std::string minRot = value.substr(0, pos);
      std::string maxRot = value.substr(pos + 1);
      memoryManager->writeMinRange(atof(minRot.c_str()));
      memoryManager->writeMaxRange(atof(maxRot.c_str()));
      Serial.print("Rango de rotación mínimo actualizado: "); Serial.println(value.c_str());
    } else if (pChar->getUUID().toString() == CHAR_UUID_SCALE_RANGE) {
      memoryManager->writeScalesRange(value.c_str());
      Serial.print("Rango de escala actualizado: "); Serial.println(value.c_str());
    }
  }
};

BLEConfig::BLEConfig() {}

void BLEConfig::begin(InternalMemoryManager* interalMemoryManager) {
  Serial.println("INITIALIZING BLEConfig...");
  memoryManager = interalMemoryManager;
  BLEDevice::init("Ignacio_Abadie_ESP32_Prototype");
  BLEServer* pServer = BLEDevice::createServer();
  BLEService* pService = pServer->createService(SERVICE_UUID);
  Serial.println("Services created");
  // Writeable and Readable Characteristics
  BLECharacteristic* pCharScaleRange = pService->createCharacteristic(
    CHAR_UUID_SCALE_RANGE,
    BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_READ
  );
  Serial.println("Scale Range Char created");
  pCharScaleRange->setCallbacks(new WriteCallback());
  // Características de notificación
  pCharRotation = pService->createCharacteristic(
    CHAR_UUID_ROTATION_MEAS,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
  );
  Serial.println("Rotation Char created");
  pCharRotation->addDescriptor(new BLE2902());
  pCharDistance = pService->createCharacteristic(
    CHAR_UUID_DISTANCE_MEAS,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
  );
  pCharDistance->addDescriptor(new BLE2902());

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
