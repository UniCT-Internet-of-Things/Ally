#include "Client.h"
String serverIP = "";
String SSID = "";
String password = "";
int port = 0;
WiFiUDP udpClient;
Preferences ClientPreferences;
void SetupWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID.c_str(), password.c_str());
  if (SSID.isEmpty() || password.isEmpty())
    return;
  while (WiFi.status() != WL_CONNECTED) {
    if (WiFi.status() == WL_NO_SSID_AVAIL) {
      ClientPreferences.begin("loraConfig", false);
      ClientPreferences.clear();
      ClientPreferences.end();
      ESP.restart();
    }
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
  udpClient.print(temp.c_str());
  udpClient.endPacket();
}