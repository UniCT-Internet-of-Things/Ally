#ifndef TAG_H
#define TAG_H
#include "Client.h"
#include "HTTPServer.h"
#include <BLEAdvertising.h>
enum state { CONFIG, OPERATIONAL };
class Tag {
private:
  String name = "";
  HTTPServer *configServer;
  Client *configClient;
  enum state currentState = CONFIG;
  void Daemon();

public:
  void SetName(String name);
  void Setup();
};
#endif