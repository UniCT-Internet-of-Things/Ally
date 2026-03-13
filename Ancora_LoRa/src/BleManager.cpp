#include "BleManager.h"
#include "LoraManager.h" // Per accedere a localAddress e destination
#include <NimBLEDevice.h>
#include <Preferences.h>
#include <SimpleKalmanFilter.h>
#define SERVICE_UUID "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHAR_ID_LOCALE_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define CHAR_ID_DEST_UUID "d1a1006a-71ce-4903-9d04-6f0144f8087b"
#define CHAR_ID_ROOM_UUID "d5a52372-e407-4eeb-8c89-89dd4dd95512"
#define UNCERTAINTY 1
Preferences blePrefs;

std::string targetMac;
SimpleKalmanFilter *filter =
    new SimpleKalmanFilter(UNCERTAINTY, UNCERTAINTY, 0.01);
int currentRssi = -100;
unsigned long lastSeenMillis = 0;

class ScanCallbacks : public NimBLEAdvertisedDeviceCallbacks {
  void onResult(NimBLEAdvertisedDevice *advertisedDevice) {

    // li ho usati per trovare il mac del mio telefono...

    // Serial.print("Trovato BLE MAC: ");
    // Serial.print(advertisedDevice->getAddress().toString().c_str());
    // Serial.printf(" intensità: %d\n", advertisedDevice->getRSSI());
    /*
    per usare il MAC
    if (String(advertisedDevice->getAddress().toString().c_str())
            .equalsIgnoreCase(targetMac)) {
      float unfilteredRssi = (float)advertisedDevice->getRSSI();
      currentRssi = (int)filter.updateEstimate(unfilteredRssi);
      lastSeenMillis = millis();

      // va constantemente in background
    }
      */
    if (advertisedDevice->getName().compare("ble-tag") == 0) {
      float unfilteredRssi = (float)advertisedDevice->getRSSI();
      currentRssi = (int)filter->updateEstimate(unfilteredRssi);
      targetMac = advertisedDevice->getAddress().toString();
      lastSeenMillis = millis();

      // va constantemente in background
    }
  }
};

void setupBleScanner() {
  NimBLEDevice::init("ESP32_Scanner");
  NimBLEScan *pBLEScan = NimBLEDevice::getScan();
  pBLEScan->setAdvertisedDeviceCallbacks(new ScanCallbacks(), true);
  pBLEScan->setActiveScan(true);
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(99);

  pBLEScan->start(0, nullptr, false);
  Serial.println("BLE Scanner avviato in background...");
}

int scanForDeviceRssi() {

  if (millis() - lastSeenMillis > 10000) {
    currentRssi = -100;
    delete filter;
    filter = new SimpleKalmanFilter(UNCERTAINTY, UNCERTAINTY, 0.01);
  }
  return currentRssi;
}

class MyCallbacks : public NimBLECharacteristicCallbacks {
  void onWrite(NimBLECharacteristic *pCharacteristic) {
    std::string rxValue = pCharacteristic->getValue();

    if (rxValue.length() > 0) {
      String temp = String(rxValue.c_str());
      temp.trim(); // pulisce il messaggio per eventuali match errati

      uint16_t valore_ricevuto = (uint16_t)temp.toInt();

      // inizio salvataggio preferenze...
      blePrefs.begin("loraConfig", false);

      if (pCharacteristic->getUUID().toString() == CHAR_ID_LOCALE_UUID) {
        localAddress = valore_ricevuto;
        blePrefs.putUChar("localAddress", localAddress);
        Serial.printf("ID Locale impostato a: 0x%02X\n", localAddress);
      } else if (pCharacteristic->getUUID().toString() == CHAR_ID_DEST_UUID) {
        destination = valore_ricevuto;
        blePrefs.putUChar("destAddress", destination);
        Serial.printf("ID Destinatario impostato a: 0x%02X\n", destination);
      } else if (pCharacteristic->getUUID().toString() == CHAR_ID_ROOM_UUID) {
        room = valore_ricevuto;
        blePrefs.putUChar("room", room);
        Serial.printf("ID Stanza impostato a: %d\n", room);
      }

      // fine salvataggio preferenze...
      blePrefs.end();
    }
  }
};

void setupBLE() {
  NimBLEDevice::init("ESP32_Config");
  NimBLEServer *pServer = NimBLEDevice::createServer();
  NimBLEService *pService = pServer->createService(SERVICE_UUID);

  NimBLECharacteristic *pIdLocaleChar = pService->createCharacteristic(
      CHAR_ID_LOCALE_UUID, NIMBLE_PROPERTY::WRITE);
  NimBLECharacteristic *pIdDestChar =
      pService->createCharacteristic(CHAR_ID_DEST_UUID, NIMBLE_PROPERTY::WRITE);

  NimBLECharacteristic *pIdRoomChar =
      pService->createCharacteristic(CHAR_ID_ROOM_UUID, NIMBLE_PROPERTY::WRITE);

  pIdLocaleChar->setCallbacks(new MyCallbacks());
  pIdDestChar->setCallbacks(new MyCallbacks());
  pIdRoomChar->setCallbacks(new MyCallbacks());

  pService->start();
  NimBLEAdvertising *pAdvertising = NimBLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();
  Serial.println("BLE in attesa di configurazione...");
}

void stopBLE() {
  NimBLEDevice::deinit(true);
  Serial.println("BLE spento. Memoria liberata.");
}