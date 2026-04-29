#include "LoraManager.h"

//valori di defaul della scheda
byte LoraManager::localAddress = 0;
byte LoraManager::destination = 0;
byte LoraManager::room = 0;
message toSend;

void LoraManager::Setup() {
  loraPreferences.begin("lora", false);
  switch (currentState) {
    case CONFIG:
      localAddress = loraPreferences.getUChar("address", 0x00);
      destination = loraPreferences.getUChar("destination", 0x00);
      room = loraPreferences.getUChar("room", 0x00);
      
      //se trova valori non di default in localAddress e Destination avvia direttamente lora
      if (localAddress != 0x00 && destination != 0x00 && room != 0x00) {
        IoTBoard::init_spi();
        if (IoTBoard::init_lora()) {
          currentState = WORKING;
          LoraDisplay(localAddress, destination, room);

          //avvia lo scanner BLE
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

//invio automatico del messaggio in stato WORKING
void LoraManager::Daemon() {
  switch (currentState) {
  case CONFIG:
    break;

  case WORKING:
    SendMessage();
    break;
  }
}

inline uint8_t loraCRC(const uint8_t* data, size_t len) {
  uint8_t crc = 0;
  for (size_t i = 0; i < len; i++) crc ^= data[i];
  return crc;
}

//funzione di invio di una stringa
void LoraManager::LoraSend(std::string packet) {
  uint8_t crc = loraCRC((const uint8_t *)packet.c_str(), packet.length());
  lora->beginPacket();
  lora->write(destination);
  lora->write(localAddress);
  lora->write(room);
  lora->write(packet.length());
  lora->write((const uint8_t *)packet.c_str(), packet.length());
  lora->write(crc);
  lora->endPacket();
}


void LoraManager::SendMessage() {
  if (xQueueReceive(BLEScanner::listaMessaggi, &toSend, pdMS_TO_TICKS(1000)) == pdPASS) {
    std::string packet = toSend.MAC;
    packet += ' ';
    packet += std::to_string(toSend.rssi);
    
    lastMAC = toSend.MAC;
    LoraSend(packet);

    uint32_t randomDelay = 500 + (esp_random() % 501);
    vTaskDelay(pdMS_TO_TICKS(randomDelay));
  }
}