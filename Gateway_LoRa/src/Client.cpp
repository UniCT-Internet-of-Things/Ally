#include "Client.h"
String serverIP = "";
String SSID = "";
String password = "";
int port = 0;
JsonDocument toSend;
void SetupWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
}
void SendToServer() {
  AsyncClient *client = new AsyncClient;

  client->onError([](void *arg, AsyncClient *client, int8_t error) {
    Serial.printf("** error occurred %s \n", client->errorToString(error));
    client->close();
    delete client;
  });
  client->onConnect([&](void *arg, AsyncClient *client) {
    Serial.printf("** client has been connected: %" PRIu16 "\n",
                  client->localPort());

    client->onDisconnect([&](void *arg, AsyncClient *client) {
      Serial.printf("** client has been disconnected: %" PRIu16 "\n",
                    client->localPort());
      client->close();
      delete client;
      SendToServer();
    });
    client->onData([](void *arg, AsyncClient *client, void *data, size_t len) {
      Serial.printf("** data received by client: %" PRIu16 ": len=%u\n",
                    client->localPort(), len);
    });
    String temp;
    serializeJson(toSend, temp);
    client->write(temp.c_str());
  });
  if (client->connect(serverIP.c_str(), port)) {
  } else {
  }
}