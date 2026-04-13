#include "BLETag.h"
void BLETag::Daemon(BLETag &tag) {
  if (BLEDevice::getAdvertising()->isAdvertising() == false)
    BLEDevice::startAdvertising();
}
void BLETag::Setup() { BLESetup(); }
void BLETag::BLESetup() {
  BLEDevice::init("ble-tag");
  BLEDevice::getAdvertising()->addTxPower();
  BLEDevice::startAdvertising();
}