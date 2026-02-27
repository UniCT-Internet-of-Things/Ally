#include "HTTPServer.h"
void HTTPServer::ServerSetup(Tag *caller, Client *client) {
  server = new AsyncWebServer(80);
  const char index_html[] PROGMEM = R"rawliteral(<!DOCTYPE HTML><html><head>
  <title>Tag Config Page</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  </head><body>
  <form action="/get" class="box" id="my-form">
  <h1>Register</h1>
  <input name="username" type="text" placeholder="">
  <input name="SSID" type="text" placeholder="">
  <input type="password" name="password" placeholder="">
  <input type="submit" value="Register">
  </form>
  </body></html>)rawliteral";
  server->on("/", HTTP_GET, [&](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", index_html);
  });
  server->on("/post", HTTP_POST, [&](AsyncWebServerRequest *request) {
    if (request->getParam("username", true)->value().isEmpty() == false) {
      caller->SetName(request->getParam("username")->value());
    }
    if (request->getParam("SSID", true)->value().isEmpty() == false) {
      client->SetSSID(request->getParam("SSID")->value());
    }
    if (request->getParam("password", true)->value().isEmpty() == false) {
      client->SetPassword(request->getParam("password")->value());
    }
  });
  server->begin();
}
void HTTPServer::Setup(Tag *caller, Client *client) {
  ServerSetup(caller, client);
  WiFi.softAP("BLE-Tag", "12345", 1, 0, 1);
  IPAddress IP = WiFi.softAPIP();
  xTaskCreate(Daemon, "myCoolTask", 4096, NULL, 2, NULL);
}
void HTTPServer::Daemon(void *params) {}