#include "BLEScanner.h"

message toSendB;

float normalizeRssi(int rssi) {
  float min = -100;
  float max = -30;
  
  float normalized = (rssi - min) / (max - min);

  if(normalized > 1.0f){
    return 1.0f;
  }else if(normalized < 0.0f){
    return 0.0f;
  }

  return normalized;
}

QueueHandle_t BLEScanner::listaMessaggi =
    xQueueCreate(5, sizeof(struct message));
SimpleKalmanFilter *BLEScanner::filter =
    new SimpleKalmanFilter(UNCERTAINTY, UNCERTAINTY, 0.1);
class ScanCallbacks : public NimBLEAdvertisedDeviceCallbacks {
  void onResult(NimBLEAdvertisedDevice *advertisedDevice);
};

void ScanCallbacks::onResult(NimBLEAdvertisedDevice *advertisedDevice) {
  if (advertisedDevice->getName().compare(TARGET_DEVICE) == 0) {
    strcpy(toSendB.MAC, advertisedDevice->getAddress().toString().c_str());
    toSendB.rssi =
        (int)BLEScanner::filter->updateEstimate(advertisedDevice->getRSSI());
    toSendB.rssi = normalizeRssi(toSendB.rssi);
    xQueueSend(BLEScanner::listaMessaggi, &toSendB, pdMS_TO_TICKS(10));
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
}