#ifndef BLESCANNER_H
#define BLESCANNER_H
#include <NimBLEDevice.h>
#include <SimpleKalmanFilter.h>
#include <vector>
#define UNCERTAINTY 10
#define TARGET_DEVICE "ble-tag"

struct message {
  char MAC[18];
  float rssi;
};
struct device {
  char MAC[18];
  SimpleKalmanFilter *kalman;
  unsigned long lastSeen;
};

class BLEScanner {
public:
  static std::vector<device> listaDispositivi;
  static QueueHandle_t listaMessaggi;
  static SimpleKalmanFilter *GetFilter(char *MAC);
  static void CleanList();
  void SetupBleScanner();

private:
};
#endif