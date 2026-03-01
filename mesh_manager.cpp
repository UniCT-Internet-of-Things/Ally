#include "mesh_manager.h"
#include <iot_board.h>

#define MESH_PREFIX "Progetto_IOT"
#define MESH_PASSWORD "Progetto_IOT"

// Definizioni delle variabili globali
stato_t stato = CONFIGURAZIONE;
int porta = 8080;
bool isGateway = false;
painlessMesh mesh;
Scheduler userScheduler;


//funzioni interne per la logica
uint32_t getGatewayId() {
    uint32_t myId = mesh.getNodeId();
    auto nodes = mesh.getNodeList();
    uint32_t minId = myId;
    for (auto const& node : nodes) {
        if (node < minId) minId = node;
    }
    return minId;
}

void decideRole() {
    uint32_t myId = mesh.getNodeId();
    uint32_t currentGateway = getGatewayId();
    isGateway = (myId == currentGateway);
}

// invio messaggio personalizzabile...

void send_message(String frase) {
    if (stato != MESSAGGIO) return;
    
    if (isGateway) {
        mesh.sendBroadcast("GW [" + String(mesh.getNodeId()) + "]: " + frase);
    } else {
        mesh.sendSingle(getGatewayId(), frase);
    }
}

// invio periodico...
Task taskSendMessage(TASK_SECOND * 5, TASK_FOREVER, []() {
    if (stato == MESSAGGIO) {
        send_message("Dati automatici dal nodo " + String(mesh.getNodeId()));
    }
});

// callback di ricezione

void receivedCallback(uint32_t from, String &msg) {
    Serial.printf("%s: Ricevuto da %u: %s\n", isGateway ? "GATEWAY" : "NODO", from, msg.c_str());
}

// setup delle varie sezioni della mesh...

void setupMeshWidgets() {
    mesh.setDebugMsgTypes(ERROR | STARTUP);
    userScheduler.addTask(taskSendMessage);
    taskSendMessage.enable();
}

void updateDisplay() {
    display->clearDisplay();
    display->setCursor(0,0);
    if (stato == CONFIGURAZIONE) {
        display->println("MOD: CONFIG");
        display->printf("Porta: %d\n", porta);
        display->println("BTN1: Start");
    } else {
        display->printf("ID: %u\n", mesh.getNodeId());
        display->println(isGateway ? "RUOLO: GATEWAY" : "RUOLO: NODO");
        display->printf("Nodi: %d | GW: %u", mesh.getNodeList().size(), getGatewayId());
    }
    display->display();
}

void handleMeshStatus() {
    if (stato == MESSAGGIO) mesh.update();
}

// gestione bottoni

void onBtn1Released(uint8_t pinBtn) {
    if (stato == CONFIGURAZIONE) {
        mesh.init(MESH_PREFIX, MESH_PASSWORD, &userScheduler, porta);
        mesh.onReceive(&receivedCallback);
        mesh.onNewConnection([](uint32_t id) { decideRole(); });
        mesh.onDroppedConnection([](uint32_t id) { decideRole(); });
        decideRole();
        stato = MESSAGGIO;
    } else {
        mesh.stop();
        stato = CONFIGURAZIONE;
    }
}

void onBtn2Released(uint8_t pinBtn) {
    if (stato == CONFIGURAZIONE) {
        porta = (porta + 1 > 8090) ? 8080 : porta + 1;
    }
}
