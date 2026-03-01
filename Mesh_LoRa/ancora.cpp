#include <Arduino.h>
#include <iot_board.h>
#include "BleManager.h"
#include "LoraManager.h"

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
        
        // aggiorno lo stato e il display
        stato = MESSAGGIO;
        
        display->clearDisplay();
        display->setCursor(0,0);
        display->println("MOD: MESSAGGIO");
        display->printf("Mio ID: 0x%02X\n", localAddress);
        display->printf("Dest: 0x%02X\n", destination);
        display->display();
        
        // Inizializza il generatore di numeri casuali per testare i valori di distanza
        randomSeed(analogRead(0));
    }
}

void setup() {
    IoTBoard::init_serial();
    IoTBoard::init_display();
    IoTBoard::init_buttons(); 

    // Collega la callback al rilascio del Bottone 1
    buttons->onBtn1Release(onBtn1Released);

    // Schermata iniziale
    display->clearDisplay();
    display->setCursor(0,0);
    display->println("MOD: CONFIG BLE");
    display->println("Invia ID via BT");
    display->println("BTN 1: avvio");
    display->display();

    // Avvia la scheda in modalità configurazione
    setupBLE();
}

void loop() {
    buttons->update();

    if (stato == MESSAGGIO) {
        
        // Aggiorna lo schermo se arrivano messaggi
        handleLoraDisplay();

        // Invia un numero random ogni 5 secondi per simulare i valori di distanza
        if (runEvery(5000)) {
            int valore_casuale = random(0, 101);
            String payload = String(valore_casuale);
            
            sendLoraMessage(payload);
            Serial.printf("Inviato dato: %d a Destinazione 0x%02X\n", valore_casuale, destination);
        }
    }
}