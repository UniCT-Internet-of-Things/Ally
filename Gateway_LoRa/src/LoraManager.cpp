#include "LoraManager.h"
// Variabili per gli indirizzi e le stanze
byte localAddress = 0x00;
int count_sent = 0;
int count = 0;
String MAC;
// Variabili per aggiornamento display
bool display_need_update = false;
byte disp_sender = 0;
byte disp_room = 0;
String disp_msg = "";
int disp_rssi = 0;
std::vector<MACContainer> MACList;
// valori base, ovvero fuori portata...
int anchor_rssi[4] = {-100, -100, -100, -100};

// associa all'id dell' ancora un idice dell'arrai rssi, la logica è stanza 1
// ancora 1 -> 0x11, stanza 2 ancora 1 -> 0x21
int getAnchorIndex(byte senderId) { return ((senderId % 4) + 4) % 4; }

// azzera i valori di rssi per una nuova lettura...
void resetAnchorData() {
  for (int i = 0; i < 4; i++) {
    anchor_rssi[i] = -100;
  }
}

// stampa in formato csv...
void printCsvRow() {
  Serial.printf("%d,%d,%d,%d\n", anchor_rssi[0], anchor_rssi[1], anchor_rssi[2],
                anchor_rssi[3]);
  // resetta i dati dopo la stampa...
  resetAnchorData();
}

boolean runEvery(unsigned long interval) {
  static unsigned long previousMillis = 0;
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    return true;
  }
  return false;
}

void onLoraReceive(int packetSize) {
  if (packetSize == 0)
    return;

  byte recipient = lora->read();
  byte sender = lora->read();
  byte incoming_room = lora->read();

  byte incomingMsgId = lora->read();
  byte incomingLength = lora->read();

  String incoming = "";
  while (lora->available()) {
    incoming += (char)lora->read();
  }

  if (incomingLength != incoming.length()) {
    Serial.println("Errore: lunghezza pacchetto non corrispondente");
    return;
  }

  if (recipient != localAddress && recipient != 255) {
    return;
  }
  // stampa in seriale...
  MAC = incoming.substring(0, incoming.indexOf(' '));
  bool isInsideList = false;
  MACContainer *found;
  for (std::vector<MACContainer>::iterator it = MACList.begin();
       it != MACList.end(); ++it) {
    if (it.base()->MAC == MAC) {
      isInsideList == true;
      found = it.base();
    }
  }
  if (isInsideList == false) {
    MACContainer *newDevice = new MACContainer;
    newDevice->MAC = MAC;
    MACList.push_back(*newDevice);
    found = newDevice;
  }
  found->AddRoom(incoming_room);
  int anchorId = getAnchorIndex(sender);
  found->GetRoom(incoming_room)->anchorRSSI[anchorId] =
      incoming.substring(incoming.indexOf(' ')).toInt();
  anchor_rssi[anchorId] = incoming.substring(incoming.indexOf(' ')).toInt();
  /*
  Serial.printf("%s: %d, %d, %d, %d in stanza: %d\n", found->MAC.c_str(),
                found->anchorRSSI[0], found->anchorRSSI[1],
                found->anchorRSSI[2], found->anchorRSSI[3], found->roomIndex);
  */
  count++;
  disp_sender = sender;
  disp_room = incoming_room;
  disp_msg = incoming;
  disp_rssi = lora->packetRssi();

  // va aggiornato
  display_need_update = true;
}

void setupLora() {
  // Inizializzazione SPI per LoRa
  IoTBoard::init_spi();
  display->println("[SPI] ok");
  display->display();

  if (IoTBoard::init_lora()) {
    lora->onReceive(onLoraReceive);
    lora->receive();
    display->println("[LoRa] ok");
  } else {
    display->println("[LoRa] error");
  }
  display->display();
}

void handleLoraDisplay() {

  if (display_need_update) {
    display->clearDisplay();
    display->setCursor(0, 0);
    display->printf("Da: 0x%02X\n", disp_sender);
    display->printf("Stanza: %d\n", disp_room);
    display->printf("Dato: %s\n", disp_msg.c_str());
    display->printf("RSSI: %d\n", disp_rssi);
    display->display();

    display_need_update = false;
  }
}