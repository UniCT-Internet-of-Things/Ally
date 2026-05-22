#include "BleManager.h"
#include "Client.h"      // Per accedere a serverIP e port
#include "LoraManager.h" // Per accedere a localAddress e destination
#include <NimBLEDevice.h>
#include <Preferences.h>

#define SERVICE_UUID "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHAR_ID_LOCALE_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define SERVER_IP_UUID "3e41a86c-4d79-4a6f-bf47-13025c02e232"
#define PORT_UUID "401e36ef-599b-44f8-904a-3550f97af221"
#define SSID_UUID "a5fa6882-8626-4cf1-a3e1-facbf14e7f81"
#define PASS_UUID "fb9376ea-ce17-4c4c-9ebf-eb6f1c5256b8"
#define CONPROT_ID "74a11120-a5e7-49de-801e-d7b305ff2ca2"
Preferences blePrefs;

class MyCallbacks : public NimBLECharacteristicCallbacks {
  void onWrite(NimBLECharacteristic *pCharacteristic) {
    std::string rxValue = pCharacteristic->getValue();

    if (rxValue.length() > 0) {
      String temp = String(rxValue.c_str());
      temp.trim(); // pulisce il messaggio per eventuali match errati
      // inizio salvataggio preferenze...
      blePrefs.begin("loraConfig", false);

      if (pCharacteristic->getUUID().toString() == CHAR_ID_LOCALE_UUID) {
        localAddress = (uint16_t)temp.toInt();
        blePrefs.putUChar("localAddress", localAddress);
        Serial.printf("ID Locale impostato a: 0x%02X\n", localAddress);
      }
      if (pCharacteristic->getUUID().toString() == SERVER_IP_UUID) {
        serverIP = temp;
        blePrefs.putString("serverIP", serverIP);
        Serial.printf("IP del server impostato come: %s\n", serverIP);
      }
      if (pCharacteristic->getUUID().toString() == PORT_UUID) {
        port = temp.toInt();
        blePrefs.putInt("port", port);
        Serial.printf("porta del server impostata: %d\n", port);
      }
      if (pCharacteristic->getUUID().toString() == SSID_UUID) {
        SSID = temp;
        blePrefs.putString("SSID", SSID);
        Serial.printf("SSID impostato: %s\n", SSID);
      }
      if (pCharacteristic->getUUID().toString() == PASS_UUID) {
        password = temp;
        blePrefs.putString("password", password);
      }
      if (pCharacteristic->getUUID().toString() == CONPROT_ID) {
        /*
        1:HTTPS
        2:TCP
        3:UDP
        */
        conProt = temp.toInt();
        blePrefs.putInt("conProt", conProt);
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
  pIdLocaleChar->setCallbacks(new MyCallbacks());
  NimBLECharacteristic *serverIPChar =
      pService->createCharacteristic(SERVER_IP_UUID, NIMBLE_PROPERTY::WRITE);
  serverIPChar->setCallbacks(new MyCallbacks());
  NimBLECharacteristic *portChar =
      pService->createCharacteristic(PORT_UUID, NIMBLE_PROPERTY::WRITE);
  portChar->setCallbacks(new MyCallbacks());
  NimBLECharacteristic *SSIDChar =
      pService->createCharacteristic(SSID_UUID, NIMBLE_PROPERTY::WRITE);
  SSIDChar->setCallbacks(new MyCallbacks());
  NimBLECharacteristic *passwordChar =
      pService->createCharacteristic(PASS_UUID, NIMBLE_PROPERTY::WRITE);
  passwordChar->setCallbacks(new MyCallbacks());
  NimBLECharacteristic *ConChar =
      pService->createCharacteristic(CONPROT_ID, NIMBLE_PROPERTY::WRITE);
  ConChar->setCallbacks(new MyCallbacks());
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