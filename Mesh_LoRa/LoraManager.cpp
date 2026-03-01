#include "LoraManager.h"

uint16_t localAddress = 0x00; // Verranno sovrascritti dal BLE
uint16_t destination = 0x00; 
int count_sent = 0;
int count = 0;
bool display_need_update = false;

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
    if(packetSize == 0){
        return;
    }

    uint16_t recipient = lora->read();
    uint16_t sender = lora->read();
    byte incomingMsgId = lora->read();
    byte incomingLength = lora->read();
    String incoming = "";
    
    while(lora->available()){
        incoming += (char)lora->read();
    }

    if(incomingLength != incoming.length()){
        Serial.println("Error: message length does not match length");
        return;
    }

    count++;
    display->clearDisplay();
    display->setCursor(0,0);
    display->printf("From: %04X\n", sender);
    display->printf("Sent to: %04X\n", recipient);
    display->printf("Message ID: %d\n", incomingMsgId);
    display->printf("Count: %d\n", count);
    display->printf("Message length: %d\n", incomingLength);
    display->printf("Message: %s\n", incoming.c_str());
    display->printf("RSSI: %d\n", lora->packetRssi());
    display->printf("Snr: %02f\n", lora->packetSnr());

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
        display_need_update = false;
        display->display();
    }
}