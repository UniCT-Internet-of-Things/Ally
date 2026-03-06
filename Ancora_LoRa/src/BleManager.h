#ifndef BLE_MANAGER_H
#define BLE_MANAGER_H

#include <Arduino.h>

void setupBLE();
void stopBLE();

void setupBleScanner();
int scanForDeviceRssi();

#endif