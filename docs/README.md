# Ally — System Architecture & Design

Questo documento descrive l'architettura tecnica del sistema **Ally**, focalizzandosi sull'**Application Layer** e sul suo ruolo di orchestrazione e integrazione con l'Edge Layer (IoT) e il Consumer Layer (Web/3D)

---

## 🛰️ Topologia di Rete (Deployment Diagram)

Il sistema è strutturato su tre domini logico-fisici distinti per garantire scalabilità e isolamento delle responsabilità.

![Deployment Diagram](./diagrams/Deployment%20Diagram.svg)

*   **Area Operativa (Edge Layer):** I Tag BLE trasmettono dati RSSI alle Ancore. Queste, tramite protocollo **LoRa**, inviano i pacchetti filtrati al Gateway (ESP32), che esegue l'inferenza TinyML.
*   **Sala Server (Application Layer):** Il cuore del sistema riceve i frame JSON tramite **UDP (Porta 5555)**. La scelta di UDP garantisce la velocità necessaria per il tracking in tempo reale e riduce l'overhead di rete.
*   **Area di Visualizzazione (Consumer Layer):** La Dashboard Web e il Digital Twin (Palantìr) consumano i dati tramite **WebSocket**, eliminando il sovraccarico del polling e garantendo una reattività istantanea.

---

## 🔄 Flusso dei Dati (Sequence Diagram)

Il ciclo di vita di un pacchetto dati, dalla generazione dell'impulso radio alla visualizzazione real-time nelle interfacce utente.

![Diagramma di Sequenza](./diagrams/Diagramma%20di%20Sequenza.svg)

1.  **Ingestion:** Il Gateway invia un datagramma UDP contenente l'identificativo MAC address e lo stato rilevato nella stanza.
2.  **Processing:** Il server valida il pacchetto e applica la logica differenziale (gestione dei pacchetti con indice negativo per segnalare l'uscita da un'area specifica).
3.  **Persistence:** Lo stato viene sincronizzato nel database MariaDB tramite un'operazione atomica di aggiornamento/inserimento.
4.  **Broadcast:** Il backend notifica immediatamente tutti i client connessi (Dashboard e Godot) tramite i canali WebSocket dedicati.

---

## 🏗️ Architettura di Sistema

Visione d'insieme dei componenti e delle interconnessioni tra i vari layer del progetto (Perception, Edge e Application), evidenziando la separazione tra logica di acquisizione e logica di presentazione.

<p align="center">
  <img src="./diagrams/Architettura%20di%20Sistema%20Ally.svg" height="1000">
</p>

---

## 🗄️ Persistenza e Schema Database

La persistenza è stata ingegnerizzata per gestire lo stato dei dispositivi tramite una logica di **Smart-Upsert** implementata via Spring Data JPA.

![Entity Device Database](./diagrams/entity_device_database.svg)

*   **Chiave Primaria:** L'indirizzo MAC del Tag funge da identificatore univoco globale del dipendente/dispositivo.
*   **Logica Upsert:** Se il dispositivo è già censito a sistema, il backend aggiorna posizione e timestamp; in caso contrario, istanzia automaticamente un nuovo record. Questo approccio garantisce l'integrità dei dati e previene ogni forma di ridondanza.

---

## 🔌 Strategia di Dispatching WebSocket

La comunicazione real-time è divisa in canali logici indipendenti per ottimizzare la banda e differenziare la logica di aggiornamento dei client.

![WebSocket Dispatching Strategy](./diagrams/WebSocket%20Dispatching%20Strategy.svg)

*   **Endpoint `/ws/dashboard`**: Gestisce notifiche leggere di refresh per la UI web tramite un sistema event-driven che minimizza il traffico dati.
*   **Endpoint `/ws/updates`**: Fornisce lo stream costante delle coordinate e il "Full State Sync" iniziale necessario per la sincronizzazione del Digital Twin nell'engine Godot.

---

## 🛠️ Note Tecniche
*   **Backend:** Java Spring Boot / Spring Data JPA.
*   **Database:** MariaDB.
*   **Protocols:** UDP (Inbound), WebSocket (Outbound), LoRa & BLE (Edge Network).

---

*System Architecture, Backend Orchestration, Data Persistence design e schemi architetturali (SVG) a cura di [Santo Alessandro Sciacca](https://www.github.com/Gamessmile).*