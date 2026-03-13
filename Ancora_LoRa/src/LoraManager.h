#ifndef LORA_MANAGER_H
#define LORA_MANAGER_H

#include <Arduino.h>
#include <iot_board.h>
#include <string>
// Variabili globali accessibili da BleManager e main
extern byte localAddress;
extern byte destination;
extern byte room;

extern int count_sent;
extern bool display_need_update;

void setupLora();
void sendLoraMessage(std::string s);
void handleLoraDisplay();
boolean runEvery(unsigned long interval);

#endif