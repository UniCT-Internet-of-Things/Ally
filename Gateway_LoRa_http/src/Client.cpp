#include "Client.h"
String serverIP = "";
String SSID = "";
String password = "";
int port = 0;
String serverName = "http://localhost:8080/";
WiFiClientSecure client;
HTTPClient httpClient;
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

}

void SendToServer(String MAC, int room) {
  if(WiFi.status()==WL_CONNECTED){
  httpClient.begin(client, serverName);
  JsonDocument toSend;
  toSend["MAC"] = MAC;
  toSend["stanza"] = room;

  String temp;
  serializeJson(toSend, temp);

  int httpResponseCode = httpClient.POST(temp);
  Serial.println(httpResponseCode);

  httpClient.end();
  }
  else{
    Serial.println("Wifi non connesso");
  }
}