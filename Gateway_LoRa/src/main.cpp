#include "BleManager.h"
#include "Client.h"
#include "LoraManager.h"
#include "NNManager.h"
#include <Arduino.h>
#include <Preferences.h>
#include <iot_board.h>

Preferences preferences;
TaskHandle_t savingTask;

// Macchina a Stati
enum stato_t { CONFIGURAZIONE, MESSAGGIO };
stato_t stato = CONFIGURAZIONE;
bool isPrintingCSV = false;

NNManager neuralNetworkWrapper;

// Callback eseguita quando si rilascia il Bottone 1
void onBtn2Released(uint8_t pinBtn) {
  if (isPrintingCSV == false)
    isPrintingCSV = true;
  else
    isPrintingCSV = false;
}

void onBtn1Released(uint8_t pinBtn) {
  if (stato == CONFIGURAZIONE) {
    Serial.println("Passaggio a Modalità MESSAGGIO...");

    // spengo il BLE per liberare memoria ed evitare conflitti radio
    stopBLE();
    SetupWifi();
    neuralNetworkWrapper.NNSetup();
    xTaskCreate(createInstances, "savingTask", 8192, NULL, 1, &savingTask);
    // avvio LoRa con i nuovi parametri impostati
    setupLora();

    // aggiorno lo stato e il display
    stato = MESSAGGIO;

    display->clearDisplay();
    display->setCursor(0, 0);
    display->println("GATEWAY");
    display->println("MOD: MESSAGGIO");
    display->printf("Mio ID: 0x%02X\n", localAddress);
    display->println("BTN 1: Reset ID"); // se in modalità messaggio si può
                                         // riconfigurare la scheda...
    display->display();

  } else if (stato == MESSAGGIO) {
    Serial.println("Reset della memoria, richiesta nuova configurazione");
    display->clearDisplay();
    display->setCursor(0, 0);
    display->println("CANCELLAZIONE...");
    display->display();

    // apre le preferenze in scrittura e resetta tutto...
    preferences.begin("loraConfig", false);
    preferences.clear();
    preferences.end();

    delay(1000); // da la possibilità di leggere lo schermo e poi riavvia il
                 // micro...
    ESP.restart();
  }
}

void setup() {
  IoTBoard::init_serial();
  IoTBoard::init_display();
  IoTBoard::init_buttons();

  // Collega la callback al rilascio del Bottone 1
  buttons->onBtn1Release(onBtn1Released);
  buttons->onBtn2Release(onBtn2Released);
  // controlla la presenza di preferenze, se non esistono imposta 0x00 come
  // base...
  preferences.begin("loraConfig", true);
  serverIP = preferences.getString("serverIP", "0.0.0.0");
  port = preferences.getInt("port", 0);
  SSID = preferences.getString("SSID", "");
  password = preferences.getString("password", "");
  localAddress = preferences.getUChar("localAddress", 0x00);
  conProt = preferences.getInt("conProt", 1);
  preferences.end();

  // inserisco una locica per saltare la configurazione se la scheda trova
  // valori già salvati...

  // trova indirizi modificati, salta l'attivazione di ble...
  if (localAddress != 0x00 || serverIP != "0.0.0.0" ||
      SSID.isEmpty() == false) {
    Serial.println("Configurazione trovata, avvio lora e passaggio a modalità "
                   "Messaggio...");
    stato = MESSAGGIO;

    // avvia direttamente lora
    setupLora();
    SetupWifi();
    neuralNetworkWrapper.NNSetup();
    xTaskCreate(createInstances, "savingTask", 8192, NULL, 1, &savingTask);
    // schermata messaggio
    display->clearDisplay();
    display->setCursor(0, 0);
    display->println("GATEWAY...");
    display->println("MOD: ASCOLTO");
    display->printf("Mio ID: 0x%02X\n", localAddress);
    display->println("BTN 1: Reset ID");
    display->display();

  } else {
    Serial.println("nessuna configurazione trovata, avvio in modalità Ble...");
    stato = CONFIGURAZIONE;

    // display iniziale
    display->clearDisplay();
    display->setCursor(0, 0);
    display->println("GATEWAY...");
    display->println("MOD: CONFIG BLE");
    display->printf("Mio ID: 0x%02X\n", localAddress);
    display->println("Invia ID via BT");
    display->println("BTN 1: avvio LoRa");
    display->display();

    // Avvia la scheda in modalità configurazione
    setupBLE();
  }
}

void loop() {
  buttons->update();

  if (stato == MESSAGGIO) {
    // Aggiorna lo schermo se arrivano messaggi
    handleLoraDisplay();

    // imposto un tempo di 2 secondi per la raccolta degli rssi da parte delle
    // ancore...
    if (runEvery(20000)) {
      neuralNetworkWrapper.CicleDevices();

      if (isPrintingCSV)
        printCsvRow();
    }
  }
}