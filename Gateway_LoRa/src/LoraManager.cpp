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
std::vector<MACContainer> MACList;
QueueHandle_t listaMessaggi = xQueueCreate(15, sizeof(struct loraMessage));
SemaphoreHandle_t semaforo = xSemaphoreCreateMutex();
float anchor_rssi[4] = {-100, -100, -100, -100};
loraMessage received;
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
  Serial.printf("%.0f,%.0f,%.0f,%.0f\n", anchor_rssi[0], anchor_rssi[1],
                anchor_rssi[2], anchor_rssi[3]);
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
    // Serial.println("Errore: lunghezza pacchetto non corrispondente");
    return;
  }

  if (recipient != localAddress && recipient != 255) {
    return;
  }
  // stampa in seriale...
  strcpy(received.MAC, incoming.substring(0, incoming.indexOf(' ')).c_str());
  received.room = incoming_room;
  received.achorIndex = getAnchorIndex(sender);
  received.rssi = incoming.substring(incoming.indexOf(' ')).toFloat();
  received.lastUpdate = millis();
  anchor_rssi[received.achorIndex] =
      incoming.substring(incoming.indexOf(' ')).toFloat();
  // manda alla lista
  xQueueSendFromISR(listaMessaggi, &received, NULL);
  count++;
  disp_sender = sender;
  disp_room = incoming_room;
  disp_msg = incoming;
  disp_rssi = lora->packetRssi();

  // va aggiornato
  display_need_update = true;
}
void writeOnVector(loraMessage &toSave) {
  if (xSemaphoreTake(semaforo, 100) == pdTRUE) {
    bool isInside = false;
    MACContainer *found;
    for (auto MACit = MACList.begin(); MACit != MACList.end(); ++MACit) {
      if (MACit->MAC == toSave.MAC) {
        isInside = true;
        found = MACit.base();
      }
    }
    if (isInside == false) {
      found = new MACContainer;
      found->MAC = toSave.MAC;
      MACList.push_back(*found);
    }
    found->lastSeen = toSave.lastUpdate;
    found->AddRoom(toSave.room);
    found->GetRoom(toSave.room)->anchorRSSI[toSave.achorIndex] = toSave.rssi;
    xSemaphoreGive(semaforo);
  } else {
    Serial.println("altro processo in sezione critica");
  }
}
void createInstances(void *pvParameters) {
  loraMessage toSave;
  BaseType_t xStatus;
  for (;;) {
    xStatus = xQueueReceive(listaMessaggi, &toSave, 0);
    // Serial.printf("dati usciti dalla queue: %s, %d, %d, %.0f\n", toSave.MAC,
    //               toSave.room, toSave.achorIndex, toSave.rssi);
    if (xStatus == pdPASS) {
      writeOnVector(toSave);
    } else {
    }
    vTaskDelay(500 / portTICK_PERIOD_MS);
  }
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