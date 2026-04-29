#include "DisplayWrapper.h"
void LoraDisplay(byte localAddress, byte destination, byte room) {
  display->clearDisplay();
  display->setCursor(0, 0);
  display->println("WORKING");
  display->printf("ID: %d\n", localAddress);
  display->printf("Gateway: %d\n", destination);
  display->printf("Room: %d", room);
  display->display();
}