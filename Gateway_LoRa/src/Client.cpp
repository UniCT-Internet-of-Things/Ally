#include "Client.h"
String serverIP = "";
String SSID = "";
String password = "";
int port = 0;
WiFiUDP udpClient;
Preferences ClientPreferences;
//AsyncClient client;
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
  /*
  client.onDisconnect(
      [](void *arg, AsyncClient *client) { Serial.printf("Disconnected.\n"); });
  client.onError([](void *arg, AsyncClient *client, int8_t error) {
    Serial.printf("Error: %s\n", client->errorToString(error));
  });
  client.onConnect(
      [](void *arg, AsyncClient *client) { Serial.printf("Connected!\n"); });
  client.onAck([](void *arg, AsyncClient *client, size_t len, uint32_t time) {
    client->close();
  });
  */
}

void SendToServer(String MAC, int room) {
  /*
  while (!client.connected()) {
    client.connect(serverIP.c_str(), port);
  }
  */

  JsonDocument toSend;
  toSend["MAC"] = MAC;
  toSend["stanza"] = room;
  udpClient.beginPacket(serverIP.c_str(), port);
  String temp;
  serializeJson(toSend, temp);
  udpClient.print(temp.c_str());
  udpClient.endPacket();
  //client.write(temp.c_str());
}