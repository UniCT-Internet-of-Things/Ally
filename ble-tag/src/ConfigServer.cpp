#include "ConfigServer.h"
void ConfigServer::ServerSetup() {
  server = new AsyncWebServer(80);
  const char index_html[] PROGMEM = R"rawliteral(<!DOCTYPE HTML><html>
  <head>
    <title>Tag Config Page</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
  </head>
  <body>
    <h1>Register</h1>
    <form action="/get" class="box" id="my-form">
      <input name="username" type="text" placeholder="username">
      <input name="SSID" type="text" placeholder="SSID">
      <input type="password" name="password" placeholder="password">
      <br>
      <input name="serverIP" placeholder="serverIP">
      <input name="port" placeholder="port">
      <input type="submit" value="Register">
    </form>
  </body>
  </html>                                                                                                                                                                                                                                   )rawliteral";
  server->on("/", HTTP_GET, [&](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", index_html);
  });
  server->on("/get", HTTP_GET, [&](AsyncWebServerRequest *request) {
    if (request->getParam("username", false)->value().isEmpty() == false) {
      tagName = request->getParam("username")->value();
    }
    if (request->getParam("SSID", false)->value().isEmpty() == false) {
      SSID = request->getParam("SSID")->value();
    }
    if (request->getParam("password", false)->value().isEmpty() == false) {
      password = request->getParam("password")->value();
    }
    if (request->getParam("serverIP", false)->value().isEmpty() == false) {
      serverIP = request->getParam("serverIP")->value();
    }
    if (request->getParam("port", false)->value().isEmpty() == false) {
      port = request->getParam("port")->value();
    }
    if (tagName.isEmpty() == false && SSID.isEmpty() == false &&
        password.isEmpty() == false && serverIP.isEmpty() == false &&
        port.isEmpty() == false) {
      configState = true;
    }
    request->send_P(200, "text/html", index_html);
  });
  server->begin();
}
bool ConfigServer::isConfigured() { return configState; }
void ConfigServer::Setup() {
  WiFi.softAP("BLE-Tag", "password", 1, 0, 4);
  IPAddress IP = WiFi.softAPIP();
  ServerSetup();
}
String ConfigServer::GetName() { return tagName; }
String ConfigServer::GetSSID() { return SSID; }
String ConfigServer::GetPassword() { return password; }
String ConfigServer::GetServerIP() { return serverIP; }
String ConfigServer::GetPort() { return port; }
// push