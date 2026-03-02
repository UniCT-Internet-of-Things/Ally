#include "BLETag.h"
#include <Arduino.h>
BLETag tag;
TaskHandle_t TagHandle;
TaskHandle_t ClientHandle;
void TagDaemonWrapper(void *param) {
  while (tag.GetEnum() != OPERATIONAL) {
    BLETag::Daemon(tag);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
  vTaskDelete(TagHandle);
}
void ClientDaemonWrapper(void *param) {
  while (tag.GetEnum() != OPERATIONAL) {
    ConfigClient::Daemon(tag.GetClient());
    vTaskDelay(500 / portTICK_PERIOD_MS);
  }
  vTaskDelete(ClientHandle);
}
void setup() {
  Serial.begin(115200);
  tag.Setup();
  xTaskCreate(TagDaemonWrapper, "TagDaemon", 2048, NULL, 2, &TagHandle);
  xTaskCreate(ClientDaemonWrapper, "ClientDaemon", 2048, NULL, 2,
              &ClientHandle);
}

void loop() {}
