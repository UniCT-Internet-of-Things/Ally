#ifndef CONFIGCLIENT_H
#define CONFIGCLIENT_H
#include <AsyncTCP.h>
#include <WiFi.h>
enum Cstate { CONNECTED, DISCONNECTED, AWAITING_CONFIG, REGISTERED };
class ConfigClient {
private:
  String SSID = "";
  String password = "";
  String serverIP = "";
  String port = "";
  enum Cstate state = AWAITING_CONFIG;
  AsyncClient *asyncClient;
  void DelConf();

public:
  void Setup();
  void SetSSID(String SSID);
  void SetPassword(String password);
  void SetServerIP(String serverIP);
  void SetupClient();
  void SetPort(String port);
  static void Daemon(ConfigClient &client);
  bool GetServerResponse();
  ~ConfigClient();
};
#endif
// push