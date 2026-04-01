#include "Client.h"
String serverIP = "";
String SSID = "";
String password = "";
int port = 0;
Preferences ClientPreferences;
AsyncClient client;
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
  client.onDisconnect(
      [](void *arg, AsyncClient *client) { Serial.printf("Disconnected.\n"); });
  client.onError([](void *arg, AsyncClient *client, int8_t error) {
    Serial.printf("Error: %s\n", client->errorToString(error));
  });
  client.onConnect(
      [](void *arg, AsyncClient *client) { Serial.printf("Connected!\n"); });
}


void SendToServer(String MAC, int room) {
  if (!client.connected()) {
    //non blocca, se non è connesso prova al ciclo successivo
    client.connect(serverIP.c_str(), port);
    return; 
  }
  
  JsonDocument toSend;
  toSend["MAC"] = MAC;
  toSend["stanza"] = room;
  
  String temp;
  serializeJson(toSend, temp);
  client.write(temp.c_str());
}