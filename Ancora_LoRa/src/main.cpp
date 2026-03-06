#include <Arduino.h>
#include <iot_board.h>
#include "BleManager.h"
#include "LoraManager.h"
#include <Preferences.h>    

Preferences preferences;

// Macchina a Stati
enum stato_t { CONFIGURAZIONE, MESSAGGIO };
stato_t stato = CONFIGURAZIONE;

// Callback eseguita quando si rilascia il Bottone 1
void onBtn1Released(uint8_t pinBtn) {
    if (stato == CONFIGURAZIONE) {
        Serial.println("Passaggio a Modalità MESSAGGIO...");
        
        // spengo il BLE per liberare memoria ed evitare conflitti radio
        stopBLE();
        
        // avvio LoRa con i nuovi parametri impostati
        setupLora();

        setupBleScanner();
        
        // aggiorno lo stato e il display
        stato = MESSAGGIO;
        
        display->clearDisplay();
        display->setCursor(0,0);
        display->println("MOD: MESSAGGIO");
        display->printf("Mio ID: 0x%02X\n", localAddress);
        display->printf("Dest: 0x%02X\n", destination);
        display->println("BTN 1: Reset ID"); // se in modalità messaggio si può riconfigurare la scheda...
        display->display();
        
        // Inizializza il generatore di numeri casuali per testare i valori di distanza
        randomSeed(analogRead(0));
    }else if(stato == MESSAGGIO){
        Serial.println("Reset della memoria, richiesta nuova configurazione");

        display->clearDisplay();
        display->setCursor(0,0);
        display->println("CANCELLAZIONE...");
        display->display();


        //apre le preferenze in scrittura e resetta tutto...
        preferences.begin("loraConfig", false);
        preferences.clear();
        preferences.end();

        delay(1000); // da la possibilità di leggere lo schermo e poi riavvia il micro...
        ESP.restart();
    }
}

void setup() {
    IoTBoard::init_serial();
    IoTBoard::init_display();
    IoTBoard::init_buttons();
    
    
    //controlla la presenza di preferenze, se non esistono imposta 0x00 come base...
    preferences.begin("loraConfig", true);

    localAddress = preferences.getUChar("localAddress", 0x00);
    destination = preferences.getUChar("destAddress", 0x00);
    room = preferences.getUChar("room", 0);

    preferences.end();

    // Collega la callback al rilascio del Bottone 1
    buttons->onBtn1Release(onBtn1Released);


    //inserisco una locica per saltare la configurazione se la scheda trova valori già salvati...

    //trova indirizi modificati, salta l'attivazione di ble...
    if(localAddress != 0x00 && destination != 0x00){
        Serial.println("Configurazione trovata, avvio lora e passaggio a modalità Messaggio...");
        stato = MESSAGGIO;

        //avvia direttamente lora
        setupLora();

        setupBleScanner();


        //schermata messaggio
        display->clearDisplay();
        display->setCursor(0,0);
        display->println("MOD: MESSAGGIO");
        display->printf("Mio ID: 0x%02X\n", localAddress);
        display->printf("Dest: 0x%02X\n", destination);
        display->println("BTN 1: Reset ID");
        display->display();
        
        
    }else {
        Serial.println("nessuna configurazione trovata, avvio in modalità Ble...");
        stato = CONFIGURAZIONE;


        //display iniziale
        display->clearDisplay();
        display->setCursor(0,0);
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

        // Invia un numero random ogni 5 secondi
        if (runEvery(3000)) {
            Serial.println("avvio scansione ble...");

            int rssi = scanForDeviceRssi();

            if(rssi != -100){
                String payload = String(rssi);
                sendLoraMessage(payload);
                Serial.printf("Dispositivo visto di recente! Inviato RSSI: %d a Destinazione 0x%02X\n", rssi, destination);
            }else{
                Serial.println("dispositivo non trovato...");
            }
        }
    }
}