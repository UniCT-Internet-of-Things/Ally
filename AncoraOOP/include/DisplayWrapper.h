#ifndef DISPLAYWRAPPER_H
#define DISPLAYWRAPPER_H
#include <iot_board.h>
#include <string>
void LoraDisplay(byte localAddress, byte destination, byte room,
                 std::string packet);
#endif