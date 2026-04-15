#ifndef CLIENT_H
#define CLIENT_H
#include <ArduinoJson.h>
#include <Preferences.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

extern String serverIP;
extern String SSID;
extern String password;
extern int port;
extern JsonDocument toSend;
void SetupWifi();
void SendToServer(String MAC, int room);
#endif