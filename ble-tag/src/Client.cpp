#include "Client.h"
void Client::Setup(Tag *caller) {}
void Client::SetSSID(String SSID) { this->SSID = SSID; }
void Client::SetPassword(String password) { this->password = password; }
void Client::Daemon(void *params) {}