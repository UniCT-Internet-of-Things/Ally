#include "ComManager.h"
void DaemonWrapper(void *pvParameters) {
  ComManager *instance = (ComManager *)pvParameters;
  while (true) {
    instance->Daemon();
    vTaskDelay(instance->GetMillis() / portTICK_PERIOD_MS);
  }
}
String ComManager::ReadSerialString() {
  while (Serial.available() == 0) {
  }
  String toReturn = Serial.readStringUntil('\n');
  toReturn.trim();
  return toReturn;
}