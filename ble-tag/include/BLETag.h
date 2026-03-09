#ifndef BLETAG_H
#define BLETAG_H
#include "ConfigClient.h"
#include "ConfigServer.h"
#include <BLEDevice.h>
#include <Preferences.h>
enum State { CONFIG, OPERATIONAL };
class BLETag {
private:
  String name = "";
  ConfigServer *configServer;
  ConfigClient *configClient;
  enum State currentState = CONFIG;
  void BLESetup();

public:
  ConfigClient &GetClient();
  void SetName(String name);
  static void Daemon(BLETag &tag);
  String GetName();
  int GetEnum();
  void Setup();
};
#endif
// push