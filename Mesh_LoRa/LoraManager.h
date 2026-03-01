#ifndef LORA_MANAGER_H
#define LORA_MANAGER_H

#include <Arduino.h>
#include <iot_board.h>

// Variabili globali accessibili da BleManager e main
extern uint16_t localAddress;
extern uint16_t destination;
extern int count_sent;
extern bool display_need_update;

void setupLora();
void sendLoraMessage(String s);
void handleLoraDisplay();
boolean runEvery(unsigned long interval);

#endif