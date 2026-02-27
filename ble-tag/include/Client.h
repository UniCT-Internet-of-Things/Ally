#ifndef CLIENT_H
#define CLIENT_H
#include "Tag.h"
#include <WiFi.h>
class Client {
private:
  String SSID = "";
  String password = "";
  void Daemon(void *params);

public:
  void Setup(Tag *caller);
  void SetSSID(String SSID);
  void SetPassword(String password);
  ~Client();
};
#endif