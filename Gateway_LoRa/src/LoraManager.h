#ifndef LORA_MANAGER_H
#define LORA_MANAGER_H

#include "MACContainer.h"
#include <Arduino.h>
#include <iot_board.h>
#include <vector>
// Variabili globali accessibili da BleManager e main
extern byte localAddress;
extern bool display_need_update;
extern String MAC;
extern std::vector<MACContainer> MACList;
// Array di dimensione fissa per il training è per la stampa in csv
extern float anchor_rssi[4];
void printCsvRow();
void resetAnchorData();

void setupLora();
void handleLoraDisplay();
boolean runEvery(unsigned long interval);

#endif