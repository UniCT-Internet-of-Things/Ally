#include "LoraManager.h"
int LoraManager::count_sent = 0;
byte LoraManager::localAddress = 0;
byte LoraManager::destination = 0;
byte LoraManager::room = 0;
message toSend;
void onLoraReceive(int packetSize) {}
void LoraManager::Setup() {
  loraPreferences.begin("lora", false);
  switch (currentState) {
  case CONFIG:
    localAddress = loraPreferences.getUChar("address", 0x00);
    destination = loraPreferences.getUChar("destination", 0x00);
    room = loraPreferences.getUChar("room", 0x00);
    if (localAddress != 0x00 && destination != 0x00 && room != 0x00) {
      IoTBoard::init_spi();
      if (IoTBoard::init_lora()) {
        lora->onReceive(onLoraReceive);
        lora->receive();
        currentState = WORKING;
        scanner.SetupBleScanner();
        loraPreferences.end();
      }
    } else {
      Config();
    }
    break;
  case WORKING:
    break;
  }
}
void LoraManager::Config() {
  delay(3000);
  Serial.print("\nLocal address: ");
  localAddress = ReadSerialString().toInt();
  Serial.printf("\n%d", localAddress);
  Serial.print("\nDestination: ");
  destination = ReadSerialString().toInt();
  Serial.printf("\n%d", destination);
  Serial.print("\nRoom: ");
  room = ReadSerialString().toInt();
  Serial.printf("\n%d", room);
  loraPreferences.putUChar("address", localAddress);
  loraPreferences.putUChar("destination", destination);
  loraPreferences.putUChar("room", room);
  loraPreferences.end();
  ESP.restart();
}
void LoraManager::Daemon() {
  switch (currentState) {
  case CONFIG:
    break;
  case WORKING:
    SendMessage();
    break;
  }
}
void LoraManager::SendMessage() {
  if (xQueueReceive(BLEScanner::listaMessaggi, &toSend, pdMS_TO_TICKS(500)) ==
      pdPASS) {
    std::string packet = toSend.MAC;
    packet.append(' ' + std::to_string(toSend.rssi));
    lastMAC = toSend.MAC;
    Serial.printf("sending: %s, length: %d\n", packet.c_str(), packet.size());
    lora->beginPacket();
    lora->write(destination);
    lora->write(localAddress);
    lora->write(room);
    lora->write(count_sent);
    lora->write(packet.length());
    lora->write((const uint8_t *)packet.c_str(), packet.length());
    lora->endPacket();
    count_sent++;
    LoraDisplay(localAddress, destination, room, packet);
    lora->receive();
  } else {
    delete BLEScanner::filter;
    BLEScanner::filter = new SimpleKalmanFilter(UNCERTAINTY, UNCERTAINTY, 0.01);
    if (lastMAC.empty() == false) {
      std::string packet = lastMAC;
      packet.append(" -100");
      Serial.printf("sending: %s\n", packet.c_str());
      lora->beginPacket();
      lora->write(destination);
      lora->write(localAddress);
      lora->write(room);
      lora->write(count_sent);
      lora->write(packet.length());
      lora->write((const uint8_t *)packet.c_str(), packet.length());
      lora->endPacket();
      count_sent++;
      LoraDisplay(localAddress, destination, room, packet);
      lora->receive();
    }
  }
}