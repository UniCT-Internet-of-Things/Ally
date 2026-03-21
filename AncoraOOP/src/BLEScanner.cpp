#include "BLEScanner.h"
QueueHandle_t BLEScanner::listaMessaggi =
    xQueueCreate(10, sizeof(struct message));
SimpleKalmanFilter *BLEScanner::filter =
    new SimpleKalmanFilter(UNCERTAINTY, UNCERTAINTY, 0.01);
class ScanCallbacks : public NimBLEAdvertisedDeviceCallbacks {
  void onResult(NimBLEAdvertisedDevice *advertisedDevice);
};

void ScanCallbacks::onResult(NimBLEAdvertisedDevice *advertisedDevice) {
  if (advertisedDevice->getName().compare("ble-tag") == 0) {
    message toSend;
    strcpy(toSend.MAC, advertisedDevice->getAddress().toString().c_str());
    toSend.rssi =
        (int)BLEScanner::filter->updateEstimate(advertisedDevice->getRSSI());
    xQueueSendFromISR(BLEScanner::listaMessaggi, &toSend, NULL);
  }
}

void BLEScanner::SetupBleScanner() {
  NimBLEDevice::init("ESP32_Scanner");
  NimBLEScan *pBLEScan = NimBLEDevice::getScan();
  pBLEScan->setAdvertisedDeviceCallbacks(new ScanCallbacks(), true);
  pBLEScan->setActiveScan(true);
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(99);
  pBLEScan->start(0, nullptr, false);
}