#include "Tag.h"
void Tag::Daemon() {}
void Tag::Setup() {
  switch (currentState) {
  case CONFIG:
    configServer = new HTTPServer();
    configClient = new Client();
    configClient->Setup(this);
    configServer->Setup(this, configClient);
    break;
  case OPERATIONAL:
    break;
  default:
    break;
  }
}
void Tag::SetName(String name) { this->name = name; }