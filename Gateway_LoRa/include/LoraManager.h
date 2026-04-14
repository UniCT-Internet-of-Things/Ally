#ifndef LORA_MANAGER_H
#define LORA_MANAGER_H

#include "MACContainer.h"
#include <Arduino.h>
#include <iot_board.h>
#include <vector>
// Variabili globali accessibili da BleManager e main
extern byte localAddress;
extern bool display_need_update;
extern std::vector<MACContainer> MACList;
extern QueueHandle_t listaMessaggi;
extern SemaphoreHandle_t semaforo;
struct loraMessage {
  char MAC[18];
  byte room = 0;
  int achorIndex = 0;
  float rssi = 0;
  unsigned long lastUpdate;
};
// Array di dimensione fissa per il training è per la stampa in csv
extern float anchor_rssi[4];
void printCsvRow();
void resetAnchorData();
void createInstances(void *pvParameters);
void writeOnVector(loraMessage &toSave);
void setupLora();
void handleLoraDisplay();
boolean runEvery(unsigned long interval);

#endif