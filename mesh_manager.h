#ifndef MESH_MANAGER_H
#define MESH_MANAGER_H

#include <Arduino.h>
#include "painlessMesh.h"

// Stati della scheda
typedef enum { CONFIGURAZIONE, MESSAGGIO } stato_t;

// Variabili esterne
extern stato_t stato;
extern int porta;
extern bool isGateway;
extern painlessMesh mesh;

// Inizializzazione e gestione
void setupMeshWidgets();
void updateDisplay();
void handleMeshStatus();

// Funzione di invio personalizzabile
// il codice invia in automatico ogni 5 secondi un messaggio, la funzione serve se si vuole inviare un messaggio a parte...
void send_message(String frase);

// Callback per i bottoni 
void onBtn1Released(uint8_t pinBtn);
void onBtn2Released(uint8_t pinBtn);

#endif
