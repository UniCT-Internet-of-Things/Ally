#include "DisplayWrapper.h"
void LoraDisplay(byte localAddress, byte destination, byte room,
                 std::string packet) {
  display->clearDisplay();
  display->setCursor(0, 0);
  display->println("WORKING");
  display->printf("ID: %d\n", localAddress);
  display->printf("Gateway: %d\n", destination);
  display->printf("M: %s\n", packet.c_str());
  display->display();
}