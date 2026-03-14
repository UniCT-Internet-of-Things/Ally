#include "Client.h"
String serverIP = "";
String SSID = "";
String password = "";
int port = 0;
WiFiUDP udpClient;
void SetupWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID.c_str(), password.c_str());
  if (SSID.isEmpty() || password.isEmpty())
    return;
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  udpClient.begin(port);
}
void SendToServer(String MAC, int room) {
  JsonDocument toSend;
  toSend["MAC"] = MAC;
  toSend["stanza"] = room;
  udpClient.beginPacket(serverIP.c_str(), port);
  String temp;
  serializeJson(toSend, temp);
  Serial.printf("sending: %s\n", temp);
  udpClient.print(temp.c_str());
  udpClient.endPacket();
}