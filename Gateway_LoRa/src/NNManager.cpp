#include "NNManager.h"
void NNManager::NNSetup() {
  if (!tf.begin(model_data)) {
    Serial.print("unable to start model\n");
  }
}
void NNManager::CicleDevices() {
  if (xSemaphoreTake(semaforo, 100) == pdTRUE) {
    for (auto MACit = MACList.begin(); MACit != MACList.end();) {
      if (millis() - MACit->lastSeen < TIMEOUT) {
        for (auto roomIterator = MACit->roomsData.begin();
             roomIterator != MACit->roomsData.end(); ++roomIterator) {
          int result = tf.predictClass(roomIterator->anchorRSSI);
          Serial.printf("%: %.4f\n", tf.predict(roomIterator->anchorRSSI));
          if (result == 0) { // dentro la stanza
            SendToServer(MACit->MAC, roomIterator->roomIndex);
          } else if (result == 1) {
            SendToServer(MACit->MAC, -(roomIterator->roomIndex));
          }
        }
        ++MACit;
      } else {
        MACit = MACList.erase(MACit);
      }
    }
    xSemaphoreGive(semaforo);
  } else {
  }
}