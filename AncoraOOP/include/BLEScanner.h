#ifndef BLESCANNER_H
#define BLESCANNER_H
#include <NimBLEDevice.h>
#include <SimpleKalmanFilter.h>

#define UNCERTAINTY 10
#define TARGET_DEVICE "ble_tag"

struct message {
  char MAC[18];
  float rssi;
};

class BLEScanner {
  public:
    static QueueHandle_t listaMessaggi;
    static SimpleKalmanFilter *filter;
    void SetupBleScanner();

  private:
};
#endif