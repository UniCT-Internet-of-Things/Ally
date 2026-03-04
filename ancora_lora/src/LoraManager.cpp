#include "LoraManager.h"

// Variabili per gli indirizzi e le stanze 
byte localAddress = 0x00; 
byte destination = 0x00; 
byte room = 0x00;

int count_sent = 0;
int count = 0;

// Variabili per aggiornamento display
bool display_need_update = false;
byte disp_sender = 0;
byte disp_room = 0;
String disp_msg = "";
int disp_rssi = 0;

void onLoraSend(){
    Serial.printf("LoRa sent: %d \n", count_sent);
}

boolean runEvery(unsigned long interval){
    static unsigned long previousMillis = 0;
    unsigned long currentMillis = millis();

    if(currentMillis - previousMillis >= interval){
        previousMillis = currentMillis;
        return true;
    }
    return false;
}

void onLoraReceive(int packetSize){
    if(packetSize == 0) return;

    byte recipient = lora->read();
    byte sender = lora->read();
    byte incoming_room = lora->read();

    byte incomingMsgId = lora->read();
    byte incomingLength = lora->read();
    
    String incoming = "";
    while(lora->available()){
        incoming += (char)lora->read();
    }

    if(incomingLength != incoming.length()){
        Serial.println("Errore: lunghezza pacchetto non corrispondente");
        return;
    }

    if(recipient != localAddress && recipient != 255){
        return;
    }

    // stampa in seriale per gateway
    Serial.printf("\n[LORA RX] Ricevuto da Ancora: 0x%02X\n", sender);
    Serial.printf("          Destinatario: 0x%02X\n", recipient);
    Serial.printf("          Stanza: %d\n", incoming_room);
    Serial.printf("          Dato: %s\n", incoming.c_str());
    Serial.printf("          RSSI: %d dBm\n", lora->packetRssi());
    Serial.println("----------------------------------------");

    count++;
    //per display
    disp_sender = sender;
    disp_room = incoming_room;
    disp_msg = incoming;
    disp_rssi = lora->packetRssi();
    
    //va aggiornato
    display_need_update = true;
}

void setupLora(){
    // Inizializzazione SPI per LoRa
    IoTBoard::init_spi();
    display->println("[SPI] ok");
    display->display();

    if (IoTBoard::init_lora()){
       lora->onReceive(onLoraReceive);
       lora->receive();
       display->println("[LoRa] ok");
    }else{
        display->println("[LoRa] error");
    }
    display->display();
}

void sendLoraMessage(String s){
    lora->beginPacket();
    lora->write(destination);
    lora->write(localAddress);
    lora->write(room);
    lora->write(count_sent);
    lora->write(s.length());
    lora->write((const uint8_t *) s.c_str(), s.length());
    lora->endPacket();

    count_sent++;
    onLoraSend();
    lora->receive(); // Torna in ricezione
}

void handleLoraDisplay(){
    
    if(display_need_update){
        display->clearDisplay();
        display->setCursor(0,0);
        display->printf("Da: 0x%02X\n", disp_sender);
        display->printf("Stanza: %d\n", disp_room);
        display->printf("Dato: %s\n", disp_msg.c_str());
        display->printf("RSSI: %d\n", disp_rssi);
        display->display();
        
        
        display_need_update = false;
    }
}