#include "LoraManager.h"

ComManager *loraInstance = new LoraManager();
TaskHandle_t loraDaemonHandle;

//salva lo stato della scheda in caso venga scollegata
Preferences preferences;

//Rimuove le preferenze e riavvia la scheda per riconfigurarla
void onBtn1Released(uint8_t pinBtn) {
  preferences.begin("lora", false);
  preferences.clear();
  preferences.end();
  ESP.restart();
}

void setup() {
  IoTBoard::init_serial();
  IoTBoard::init_buttons();
  IoTBoard::init_display();

  buttons->onBtn1Release(onBtn1Released);

  loraInstance->Setup();
  loraInstance->SetMillis(1000);

  xTaskCreate(DaemonWrapper, "loraDaemon", 8192, loraInstance, 1,
              &loraDaemonHandle);
}

void loop() { 
  buttons->update(); 
  vTaskDelay(10 / portTICK_PERIOD_MS);
}
