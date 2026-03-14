#include "NNManager.h"
void NNManager::NNSetup() {
  if (!tf.begin(model_data)) {
    Serial.print("unable to start model\n");
  }
}
float NNManager::NNPredict(float *anchorData) { return tf.predict(anchorData); }
void NNManager::CicleDevices() {
  for (auto MACit = MACList.begin(); MACit != MACList.end(); ++MACit) {
    for (auto roomIterator = MACit->roomsData.begin();
         roomIterator != MACit->roomsData.end(); ++roomIterator) {
      float result = NNPredict(roomIterator->anchorRSSI);
      if (result == 0) { // dentro la stanza
        SendToServer(MACit->MAC, roomIterator->roomIndex);
      } else if (result == 1) {
        SendToServer(MACit->MAC, -(roomIterator->roomIndex));
      }
    }
  }
}