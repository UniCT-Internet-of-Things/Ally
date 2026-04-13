#include "BLETag.h"
#include <Arduino.h>
BLETag tag;
TaskHandle_t TagHandle;
void TagDaemonWrapper(void *param) {
  while (true) {
    BLETag::Daemon(tag);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
  vTaskDelete(TagHandle);
}
void setup() {
  Serial.begin(115200);
  tag.Setup();
  xTaskCreate(TagDaemonWrapper, "TagDaemon", 2048, NULL, 2, &TagHandle);
}

void loop() {}
// push