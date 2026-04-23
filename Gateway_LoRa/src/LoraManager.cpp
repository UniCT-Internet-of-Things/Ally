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
float anchor_rssi[4] = {0.0f, 0.0f, 0.0f, 0.0f};
loraMessage received;

int getAnchorIndex(byte senderId) { return senderId - 1; }

// azzera i valori di rssi per una nuova lettura...
void resetAnchorData() {
  for (int i = 0; i < 4; i++) {
    anchor_rssi[i] = 0.0f;
  }
}

inline uint8_t loraCRC(const uint8_t *data, size_t len) {
  uint8_t crc = 0;
  for (size_t i = 0; i < len; i++)
    crc ^= data[i];
  return crc;
}

// stampa in formato csv...
void printCsvRow() {
  // isInRoom(anchor_rssi);
  Serial.printf("%.4f,%.4f,%.4f,%.4f\n", anchor_rssi[0], anchor_rssi[1],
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
  byte incomingLength = lora->read();

  // sostituita la string con buffer perchè IRS
  char incoming[64];
  int i = 0;
  while (lora->available() && i < incomingLength) {
    incoming[i++] = (char)lora->read();
  }
  incoming[i] = '\0';

  byte receivedCRC = lora->available() ? lora->read() : 0;

  if (incomingLength != i)
    return;
  if (recipient != localAddress && recipient != 255)
    return;

  byte computedCRC = loraCRC((const uint8_t *)incoming, i);
  if (computedCRC != receivedCRC)
    return;

  // parsing manuale
  char *spaceIndex = strchr(incoming, ' ');
  if (spaceIndex != nullptr) {
    int macLen = spaceIndex - incoming;
    if (macLen < 18) {
      strncpy(received.MAC, incoming, macLen);
      received.MAC[macLen] = '\0';
    }
    received.rssi = atof(spaceIndex + 1);
  }

  received.room = incoming_room;
  received.achorIndex = getAnchorIndex(sender);
  received.lastUpdate = millis();
  // anchor_rssi[received.achorIndex] = received.rssi;

  // invio alla coda
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;
  xQueueSendFromISR(listaMessaggi, &received, &xHigherPriorityTaskWoken);
  if (xHigherPriorityTaskWoken) {
    portYIELD_FROM_ISR();
  }

  count++;
  disp_sender = sender;
  disp_room = incoming_room;
  disp_msg = incoming;
  disp_rssi = lora->packetRssi();

  display_need_update = true;
}

void writeOnVector(loraMessage &toSave) {
  if (xSemaphoreTake(semaforo, pdMS_TO_TICKS(100)) == pdTRUE) {
    MACContainer *found = nullptr;

    // usa i puntatori per cercare
    for (auto &mac : MACList) {
      if (mac.MAC == String(toSave.MAC)) {
        found = &mac;
        break;
      }
    }

    // se non lo trova lo inserisce
    if (found == nullptr) {
      MACContainer newContainer;
      newContainer.MAC = String(toSave.MAC);
      MACList.push_back(newContainer);
      found = &MACList.back(); // ultimo elemento
    }

    // aggiorna i dati
    found->lastSeen = toSave.lastUpdate;
    found->AddRoom(toSave.room);

    roomData *rData = found->GetRoom(toSave.room);
    if (rData != nullptr) {
      rData->anchorRSSI[toSave.achorIndex] = toSave.rssi;
    }
    xSemaphoreGive(semaforo);
  } else {
    Serial.println("Altro processo in sezione critica");
  }
}

void createInstances(void *pvParameters) {
  loraMessage toSave;
  for (;;) {
    // prova a leggere per 10 tick
    if (xQueueReceive(listaMessaggi, &toSave, pdMS_TO_TICKS(10)) == pdPASS) {
      writeOnVector(toSave);
    } else {
      // se la coda è vuota si mette in pausa
      vTaskDelay(100 / portTICK_PERIOD_MS);
    }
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