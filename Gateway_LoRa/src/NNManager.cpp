#include "NNManager.h"
void NNManager::NNSetup() {
  if (!tf.begin(model_data)) {
    Serial.print("unable to start model\n");
  }
}
void NNManager::ResetRoom(float *ancore) {
  for (int i = 0; i < 4; i++) {
    ancore[i] = 0.0f;
  }
}
void NNManager::ExitFromAllRooms(MACContainer &toDelete) {
  for (auto roomIt = toDelete.roomsData.begin();
       roomIt != toDelete.roomsData.end(); ++roomIt) {
    SendToServer(toDelete.MAC, -(roomIt->roomIndex));
  }
}
void NNManager::CicleDevices() {
  if (xSemaphoreTake(semaforo, 100) == pdTRUE) {
    for (auto MACit = MACList.begin(); MACit != MACList.end();) {
      if (millis() - MACit->lastSeen < TIMEOUT) {
        for (auto roomIterator = MACit->roomsData.begin();
             roomIterator != MACit->roomsData.end(); ++roomIterator) {
          float result = tf.predict(roomIterator->anchorRSSI);
          if (result >= 0.6f) { // dentro la stanza
            SendToServer(MACit->MAC, roomIterator->roomIndex);
          } else {
            SendToServer(MACit->MAC, -roomIterator->roomIndex);
          }
          Serial.printf(
              "%s:[%.2f, %.2f, %.2f, %.2f]:%.2f\n", MACit->MAC.c_str(),
              roomIterator->anchorRSSI[0], roomIterator->anchorRSSI[1],
              roomIterator->anchorRSSI[2], roomIterator->anchorRSSI[3], result);
          ResetRoom(roomIterator->anchorRSSI);
        }
        ++MACit;
      } else {
        ExitFromAllRooms(*MACit);
        MACit = MACList.erase(MACit);
      }
    }
    xSemaphoreGive(semaforo);
  } else {
  }
}