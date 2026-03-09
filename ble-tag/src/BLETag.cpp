#include "BLETag.h"
Preferences preferences;
void BLETag::Daemon(BLETag &tag) {
  switch (tag.currentState) {
  case CONFIG:
    if (tag.configServer->isConfigured()) {
      tag.SetName(tag.configServer->GetName());
      tag.configClient->SetSSID(tag.configServer->GetSSID());
      tag.configClient->SetPassword(tag.configServer->GetPassword());
      tag.configClient->SetServerIP(tag.configServer->GetServerIP());
      tag.configClient->SetPort(tag.configServer->GetPort());

      preferences.putString("name", tag.configServer->GetName());
      preferences.putString("SSID", tag.configServer->GetSSID());
      preferences.putString("password", tag.configServer->GetPassword());
      preferences.putString("serverIP", tag.configServer->GetServerIP());
      preferences.putString("port", tag.configServer->GetPort());
    }
    if (tag.configClient->GetServerResponse()) {
      tag.currentState = OPERATIONAL;
      preferences.putInt("currentState", tag.currentState);
    }
    break;
  case OPERATIONAL:
    if (BLEDevice::getAdvertising()->isAdvertising() == false)
      BLEDevice::startAdvertising();
    break;
  }
}
void BLETag::Setup() {
  preferences.begin("savedPref", false);
  currentState = (State)preferences.getInt("currentState", OPERATIONAL);
  name = preferences.getString("name", "ble-tag");
  switch (currentState) {
  case CONFIG:
    configClient = new ConfigClient();
    configServer = new ConfigServer();
    configClient->SetSSID(preferences.getString("SSID", ""));
    configClient->SetPassword(preferences.getString("password", ""));
    configClient->SetServerIP(preferences.getString("serverIP", ""));
    configClient->SetPort(preferences.getString("port", ""));
    configServer->Setup();
    break;
  case OPERATIONAL:
    preferences.end();
    BLESetup();
    break;
  default:
    break;
  }
}
void BLETag::BLESetup() {
  BLEDevice::init(this->name);
  BLEDevice::getAdvertising()->addTxPower();
  BLEDevice::startAdvertising();
}
void BLETag::SetName(String name) { this->name = name; }
String BLETag::GetName() { return this->name; }
int BLETag::GetEnum() { return this->currentState; }
ConfigClient &BLETag::GetClient() { return *configClient; }
// push