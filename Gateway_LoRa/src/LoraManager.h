#ifndef LORA_MANAGER_H
#define LORA_MANAGER_H

#include <Arduino.h>
#include <iot_board.h>

// Variabili globali accessibili da BleManager e main
extern byte localAddress;
extern bool display_need_update;

// Array di dimensione fissa per il training è per la stampa in csv
extern int anchor_rssi[5];
void printCsvRow();
void resetAnchorData();

void setupLora();
void handleLoraDisplay();
boolean runEvery(unsigned long interval);

#endif