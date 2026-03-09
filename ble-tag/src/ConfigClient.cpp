#include "ConfigClient.h"
void ConfigClient::Setup() {}
void ConfigClient::SetupClient() {
  asyncClient = new AsyncClient;
  asyncClient->onError([](void *arg, AsyncClient *client, int8_t error) {
    Serial.printf("** error occurred %s \n", client->errorToString(error));
    client->close();
    delete client;
  });
  asyncClient->onConnect([&](void *arg, AsyncClient *client) {
    Serial.printf("** client has been connected: %" PRIu16 "\n",
                  client->localPort());

    client->onDisconnect([&](void *arg, AsyncClient *client) {
      Serial.printf("** client has been disconnected: %" PRIu16 "\n",
                    client->localPort());
      client->close();
      delete client;
    });

    client->onData([&](void *arg, AsyncClient *client, void *data, size_t len) {
      Serial.printf("** data received by client: %" PRIu16 ": len=%u\n",
                    client->localPort(), len);
      state = REGISTERED;
    });
    client->write("hi"); // convert to json request
  });
  asyncClient->connect(serverIP.c_str(), (uint16_t)port.toInt());
}
void ConfigClient::Daemon(ConfigClient &client) {
  switch (client.state) {
  case AWAITING_CONFIG:
    if (client.SSID.isEmpty() == false && client.password.isEmpty() == false) {
      WiFi.begin(client.SSID, client.password, 1);
      client.state = DISCONNECTED;
    }
    break;
  case DISCONNECTED:
    if (WiFi.status() == WL_CONNECT_FAILED &&
        WiFi.status() == WL_NO_SSID_AVAIL) {
      client.DelConf();
      client.state = AWAITING_CONFIG;
    } else if (WiFi.status() == WL_CONNECTED) {
      client.state = CONNECTED;
    }
    break;
  case CONNECTED:
    if (client.asyncClient == nullptr)
      client.SetupClient();
    break;
  default:
    break;
  }
}
void ConfigClient::DelConf() {
  SSID = "";
  password = "";
  serverIP = "";
  port = "";
}
bool ConfigClient::GetServerResponse() { return state == REGISTERED; }
void ConfigClient::SetSSID(String SSID) { this->SSID = SSID; }
void ConfigClient::SetPassword(String password) { this->password = password; }
void ConfigClient::SetServerIP(String serverIP) { this->serverIP = serverIP; }
void ConfigClient::SetPort(String port) { this->port = port; }
// push