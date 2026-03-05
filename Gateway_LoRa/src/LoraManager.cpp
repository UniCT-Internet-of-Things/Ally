#include "LoraManager.h"

// Variabili per gli indirizzi e le stanze 
byte localAddress = 0x00; 


int count_sent = 0;
int count = 0;

// Variabili per aggiornamento display
bool display_need_update = false;
byte disp_sender = 0;
byte disp_room = 0;
String disp_msg = "";
int disp_rssi = 0;

//valori base, ovvero fuori portata...
int anchor_rssi[5] = {-100, -100, -100, -100, -100};

//associa all'id dell' ancora un idice dell'arrai rssi, la logica è stanza 1 ancora 1 -> 0x11, stanza 2 ancora 1 -> 0x21
int getAnchorIndex(byte senderId){
    switch (senderId){
        case 0x11:
            return 0;
            break;

        case 0x12:
            return 1;
            break;
        
        case 0x21:
            return 2;
            break;
    
        case 0x22:
            return 3;
            break;

        case 0x31:
            return 4;
            break;
    }

    //in caso di errore...
    return -1;
}

//azzera i valori di rssi per una nuova lettura...
void resetAnchorData(){
    for(int i = 0; i < 5; i++){
        anchor_rssi[i] = -100;
    }
}

//stampa in formato csv...
void printCsvRow(){
    Serial.printf("%d,%d,%d,%d,%d\n", anchor_rssi[0], anchor_rssi[1], anchor_rssi[2], anchor_rssi[3], anchor_rssi[4]);

    //resetta i dati dopo la stampa...
    resetAnchorData();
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

    if(recipient != localAddress && recipient!= 255){
        return;
    }

    // stampa in seriale...
    int anchorId = getAnchorIndex(sender);
    if (anchorId != -1){
        anchor_rssi[anchorId] = incoming.toInt();
    }

    


    //per display
    count++;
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