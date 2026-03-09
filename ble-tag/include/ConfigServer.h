#ifndef CONFIGSERVER_H
#define CONFIGSERVER_H
#include <ESPAsyncWebServer.h>
#include <WiFi.h>
class ConfigServer {
private:
  AsyncWebServer *server;
  bool configState = false;
  String tagName, SSID, password, serverIP, port;
  void ServerSetup();

public:
  void Setup();
  bool isConfigured();
  String GetName();
  String GetSSID();
  String GetPassword();
  String GetServerIP();
  String GetPort();
  ~ConfigServer();
};
#endif
// push