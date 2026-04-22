#ifndef NNMANAGER_H
#define NNMANAGER_H
#include "Client.h"
#include "LoraManager.h"
#include "model.h"
#include <EloquentTinyML.h>
#define ARENA_SIZE 3000
#define TF_NUM_INPUTS 4
#define TF_NUM_OUTPUTS 1
#define TIMEOUT 5000
class NNManager {
private:
  Eloquent::TinyML::TfLite<TF_NUM_INPUTS, TF_NUM_OUTPUTS, ARENA_SIZE> tf;
  void ResetRoom(float *ancore);
  void ExitFromAllRooms(MACContainer &toDelete);

public:
  void NNSetup();
  void CicleDevices();
};
#endif