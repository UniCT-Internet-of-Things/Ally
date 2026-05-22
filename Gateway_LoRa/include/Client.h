#ifndef CLIENT_H
#define CLIENT_H
#include <ArduinoJson.h>
#include <AsyncTCP.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <WiFiUdp.h>
extern WiFiClientSecure clientHttps;
extern HTTPClient httpClient;
extern String serverIP;
extern String SSID;
extern String password;
extern int port;
extern int conProt;
extern JsonDocument toSend;
void SetupWifi();
void SendToServer(String MAC, int room);
#endif