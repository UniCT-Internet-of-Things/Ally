/*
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
        Serial.println("\n[GATEWAY] Passaggio a Modalità ASCOLTO...");
        
        // spengo il BLE per liberare la memoria
        stopBLE();
        
        // avvio il modulo LoRa
        setupLora();
        
        // cambio stato e aggiorna lo schermo
        stato = MESSAGGIO;
        
        display->clearDisplay();
        display->setCursor(0,0);
        display->println("MOD: GATEWAY");
        display->printf("Mio ID: 0x%02X\n", localAddress);
        display->println("In ascolto...");
        display->display();
    }
}

void setup() {
    IoTBoard::init_serial();
    IoTBoard::init_display();
    IoTBoard::init_buttons();

    // Collega il bottone alla funzione di cambio stato
    buttons->onBtn1Release(onBtn1Released);

    //metto address e destinazione standard in caso di mancato input
    localAddress = 0xFF; 
    destination = 0x00; 

    // Schermata iniziale
    display->clearDisplay();
    display->setCursor(0,0);
    display->println("MOD: GATEWAY");
    display->println("Configura via BLE");
    display->println("Poi premi BTN 1");
    display->display();

    // Avvia in modalità BLE
    setupBLE();
}

void loop() {
    buttons->update();

    if (stato == MESSAGGIO) {
        //la gestione avviene nell'altro file, questo aggiorna lo schermo se ce nè bisogno...
        handleLoraDisplay();
    }
}
*/