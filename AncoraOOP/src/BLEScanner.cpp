#include "BLEScanner.h"

message toSendB;

SemaphoreHandle_t semaforo = xSemaphoreCreateMutex();
std::vector<device> BLEScanner::listaDispositivi;
TaskHandle_t cleanHandle;
float normalizeRssi(int rssi) {
  float min = -100;
  float max = -30;

  float normalized = (rssi - min) / (max - min);

  if (normalized > 1.0f) {
    return 1.0f;
  } else if (normalized < 0.0f) {
    return 0.0f;
  }

  return normalized;
}

QueueHandle_t BLEScanner::listaMessaggi =
    xQueueCreate(5, sizeof(struct message));
class ScanCallbacks : public NimBLEAdvertisedDeviceCallbacks {
  void onResult(NimBLEAdvertisedDevice *advertisedDevice);
};

void ScanCallbacks::onResult(NimBLEAdvertisedDevice *advertisedDevice) {
  if (advertisedDevice->getName().compare(TARGET_DEVICE) == 0) {
    strcpy(toSendB.MAC, advertisedDevice->getAddress().toString().c_str());
    SimpleKalmanFilter *sendKalman = BLEScanner::GetFilter(toSendB.MAC);
    if (sendKalman != nullptr) {
      toSendB.rssi =
          (int)sendKalman->updateEstimate(advertisedDevice->getRSSI());
      toSendB.rssi = normalizeRssi(toSendB.rssi);
      xQueueSend(BLEScanner::listaMessaggi, &toSendB, pdMS_TO_TICKS(10));
    }
  }
}
SimpleKalmanFilter *BLEScanner::GetFilter(char *MAC) {
  if (xSemaphoreTake(semaforo, pdMS_TO_TICKS(1000)) == pdTRUE) {
    SimpleKalmanFilter *found = nullptr;
    for (auto it = listaDispositivi.begin(); it != listaDispositivi.end();
         ++it) {
      if (strcmp(MAC, it->MAC) == 0) {
        found = it->kalman;
        it->lastSeen = millis();
        xSemaphoreGive(semaforo);
        return found;
      }
    }
    device newDevice;
    newDevice.kalman = new SimpleKalmanFilter(UNCERTAINTY, UNCERTAINTY, 0.1);
    newDevice.lastSeen = millis();
    strcpy(newDevice.MAC, MAC);
    listaDispositivi.push_back(newDevice);
    SimpleKalmanFilter *toReturn = listaDispositivi.back().kalman;
    xSemaphoreGive(semaforo);
    return toReturn;
  } else {
    return nullptr;
  }
}
void BLEScanner::CleanList() {
  if (xSemaphoreTake(semaforo, pdMS_TO_TICKS(1000)) == pdTRUE) {
    for (auto it = listaDispositivi.begin(); it != listaDispositivi.end();) {
      if (millis() - it->lastSeen > 5000) {
        delete it->kalman;
        it = listaDispositivi.erase(it);
      } else
        ++it;
    }
    xSemaphoreGive(semaforo);
  }
}
void CleanListWrapper(void *pvParameters) {
  while (true) {
    BLEScanner::CleanList();
    vTaskDelay(4000 / portTICK_PERIOD_MS);
  }
}
void BLEScanner::SetupBleScanner() {
  NimBLEDevice::init("ESP32_Scanner");
  NimBLEScan *pBLEScan = NimBLEDevice::getScan();
  pBLEScan->setAdvertisedDeviceCallbacks(new ScanCallbacks(), true);
  pBLEScan->setActiveScan(true);
  pBLEScan->setInterval(400);
  pBLEScan->setWindow(399);
  pBLEScan->start(0, nullptr, false);
  xTaskCreate(CleanListWrapper, "cleanDaemon", 8192, nullptr, 1, &cleanHandle);
}