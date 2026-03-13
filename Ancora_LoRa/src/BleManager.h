#ifndef BLE_MANAGER_H
#define BLE_MANAGER_H
#include <Arduino.h>
#include <string>
extern std::string targetMac;
void setupBLE();
void stopBLE();

void setupBleScanner();
int scanForDeviceRssi();

#endif