#ifndef COMMANAGER_H
#define COMMANAGER_H
#include <iot_board.h>
void DaemonWrapper(void *pvParameters);
enum state { CONFIG, WORKING };
class ComManager {
private:
  int millis = 500;

public:
  virtual void Setup() = 0;
  virtual void Daemon() = 0;
  int GetMillis() { return millis; }
  void SetMillis(int millis) { this->millis = millis; }
  String ReadSerialString();
};
#endif