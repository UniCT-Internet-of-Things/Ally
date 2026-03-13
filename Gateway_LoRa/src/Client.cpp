#include "Client.h"
String serverIP = "";
String SSID = "";
String password = "";
int port = 0;
JsonDocument toSend;
WiFiUDP udpClient;
void SetupWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID.c_str(), password.c_str());
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  udpClient.begin(port);
}
void SendToServer() {
  if (WiFi.status() != WL_CONNECTED)
    SetupWifi();
  udpClient.beginPacket(serverIP.c_str(), port);
  String temp;
  serializeJson(toSend, temp);
  udpClient.print(temp.c_str());
  udpClient.endPacket();
}