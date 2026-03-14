#ifndef NNMANAGER_H
#define NNMANAGER_H
#include "Client.h"
#include "LoraManager.h"
#include "model.h"
#include <EloquentTinyML.h>
#define ARENA_SIZE 2500
#define TF_NUM_INPUTS 4
#define TF_NUM_OUTPUTS 1
class NNManager {
private:
  Eloquent::TinyML::TfLite<TF_NUM_INPUTS, TF_NUM_OUTPUTS, ARENA_SIZE> tf;
  float NNPredict(float *anchorData);

public:
  void NNSetup();
  void CicleDevices();
};
#endif