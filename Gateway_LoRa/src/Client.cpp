#include "Client.h"
String serverIP = "";
String SSID = "";
String password = "";
int port = 0;
int conProt = 0;
WiFiUDP udpClient;
Preferences ClientPreferences;
WiFiClientSecure clientHttps;
HTTPClient httpClient;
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
  switch (conProt) {
  case 1: // https
    break;
  case 2: // tcp
    client.onDisconnect([](void *arg, AsyncClient *client) {
      Serial.printf("Disconnected.\n");
    });
    client.onError([](void *arg, AsyncClient *client, int8_t error) {
      Serial.printf("Error: %s\n", client->errorToString(error));
    });
    client.onConnect(
        [](void *arg, AsyncClient *client) { Serial.printf("Connected!\n"); });
    client.onAck([](void *arg, AsyncClient *client, size_t len, uint32_t time) {
      client->close();
    });
    break;
  case 3: // udp
    udpClient.begin(port);
    break;
  default:
    break;
  }
}

void SendToServer(String MAC, int room) {
  JsonDocument toSend;
  toSend["MAC"] = MAC;
  toSend["stanza"] = room;
  String temp;
  serializeJson(toSend, temp);
  /*
  while (!client.connected()) {
    client.connect(serverIP.c_str(), port);
  }
  */
  switch (conProt) {
  case 1: // https
    if (WiFi.status() == WL_CONNECTED) {
      clientHttps.setInsecure();
      httpClient.begin(clientHttps, serverIP, port, "/api/telemetry", true);
      httpClient.addHeader("Content-Type", "application/json");
      int httpResponseCode = httpClient.POST(temp);
      Serial.printf("http: %s\n",
                    httpClient.errorToString(httpResponseCode).c_str());
      httpClient.end();
    }
    break;
  case 2: // tcp
    while (!client.connected()) {
      client.connect(serverIP.c_str(), port);
    }
    client.write(temp.c_str());
    break;
  case 3: // udp
    udpClient.beginPacket(serverIP.c_str(), port);
    udpClient.print(temp.c_str());
    udpClient.endPacket();
    break;
  default:
    break;
  }
}