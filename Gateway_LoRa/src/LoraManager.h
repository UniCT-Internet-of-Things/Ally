#ifndef LORA_MANAGER_H
#define LORA_MANAGER_H

#include <Arduino.h>
#include <iot_board.h>

// Variabili globali accessibili da BleManager e main
extern byte localAddress;

extern bool display_need_update;

void setupLora();
void handleLoraDisplay();
boolean runEvery(unsigned long interval);

#endif