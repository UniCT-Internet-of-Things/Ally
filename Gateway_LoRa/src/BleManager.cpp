#include "BleManager.h"
#include "LoraManager.h" // Per accedere a localAddress e destination
#include <NimBLEDevice.h>
#include <Preferences.h>

#define SERVICE_UUID "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHAR_ID_LOCALE_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

Preferences blePrefs;   

class MyCallbacks: public NimBLECharacteristicCallbacks {
    void onWrite(NimBLECharacteristic *pCharacteristic) {
        std::string rxValue = pCharacteristic->getValue();
        
        if (rxValue.length() > 0) {
            String temp = String(rxValue.c_str());
            temp.trim(); // pulisce il messaggio per eventuali match errati
            
            
            uint16_t valore_ricevuto = (uint16_t)temp.toInt();

            //inizio salvataggio preferenze...
            blePrefs.begin("loraConfig", false);

            if (pCharacteristic->getUUID().toString() == CHAR_ID_LOCALE_UUID) {
                localAddress = valore_ricevuto;
                blePrefs.putUChar("localAddress",  localAddress);
                Serial.printf("ID Locale impostato a: 0x%02X\n", localAddress);
            }

            //fine salvataggio preferenze...
            blePrefs.end();
        }
    }
};

void setupBLE() {
    NimBLEDevice::init("ESP32_Config");
    NimBLEServer *pServer = NimBLEDevice::createServer();
    NimBLEService *pService = pServer->createService(SERVICE_UUID);

    NimBLECharacteristic *pIdLocaleChar = pService->createCharacteristic(
                                        CHAR_ID_LOCALE_UUID,
                                        NIMBLE_PROPERTY::WRITE
                                     );

    pIdLocaleChar->setCallbacks(new MyCallbacks());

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