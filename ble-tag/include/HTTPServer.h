#ifndef HTTPSERVER_H
#define HTTPSERVER_H
#include "Client.h"
#include "Tag.h"
#include <ESPAsyncWebServer.h>
#include <WiFi.h>
class HTTPServer {
private:
  AsyncWebServer *server;
  void Daemon(void *params);
  void ServerSetup(Tag *caller, Client *client);

public:
  void Setup(Tag *caller, Client *client);
  ~HTTPServer();
};
#endif