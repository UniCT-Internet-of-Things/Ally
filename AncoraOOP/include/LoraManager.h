#ifndef LORAMANAGER_H
#define LORAMANAGER_H

#include "BLEScanner.h"
#include "ComManager.h"
#include "DisplayWrapper.h"
#include <Preferences.h>
#include <string>

class LoraManager : public virtual ComManager {
private:
  state currentState = CONFIG;
  Preferences loraPreferences;

  void Config();
  void SendMessage();
  void LoraSend(std::string packet);

  std::string lastMAC = "";
  BLEScanner scanner;

public:
  static byte localAddress;
  static byte destination;
  static byte room;
  static int count_sent;
  
  void Setup() override;
  void Daemon() override;
};
#endif