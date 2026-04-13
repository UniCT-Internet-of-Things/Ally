#ifndef BLETAG_H
#define BLETAG_H
#include <BLEDevice.h>
class BLETag {
private:
  void BLESetup();

public:
  void SetName(String name);
  static void Daemon(BLETag &tag);
  String GetName();
  int GetEnum();
  void Setup();
};
#endif
// push