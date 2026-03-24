#include "BLEScanner.h"

message toSendB;

QueueHandle_t BLEScanner::listaMessaggi =
    xQueueCreate(5, sizeof(struct message));
SimpleKalmanFilter *BLEScanner::filter =
    new SimpleKalmanFilter(UNCERTAINTY, UNCERTAINTY, 0.01);
class ScanCallbacks : public NimBLEAdvertisedDeviceCallbacks {
  void onResult(NimBLEAdvertisedDevice *advertisedDevice);
};

void ScanCallbacks::onResult(NimBLEAdvertisedDevice *advertisedDevice) {
  if (advertisedDevice->getName().compare("ble-tag") == 0) {
    strcpy(toSendB.MAC, advertisedDevice->getAddress().toString().c_str());
    toSendB.rssi =
        (int)BLEScanner::filter->updateEstimate(advertisedDevice->getRSSI());
    xQueueSendFromISR(BLEScanner::listaMessaggi, &toSendB, NULL);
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