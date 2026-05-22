# 📡 Ally — Sistema IoT di Localizzazione Indoor

![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Java](https://img.shields.io/badge/Java-ED8B00?style=for-the-badge&logo=openjdk&logoColor=white)
![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black)
![GDScript](https://img.shields.io/badge/GDScript-478CBF?style=for-the-badge&logo=godot-engine&logoColor=white)
![Spring Boot](https://img.shields.io/badge/Spring_Boot-6DB33F?style=for-the-badge&logo=spring-boot&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![Shell](https://img.shields.io/badge/Shell_Script-4E9A06?style=for-the-badge&logo=gnu-bash&logoColor=white)

Ally è un sistema IoT per la **localizzazione indoor** in ambienti aziendali, industriali o sanitari. Attraverso piccoli tag (indossabili dal personale o applicabili a qualsiasi tipo di oggetto, macchinario o asset) e un'architettura distribuita a tre livelli, Ally permette di tracciare in tempo reale la posizione di persone e cose all'interno di un edificio — in modo discreto, efficiente e scalabile.

---

## Scenari d'uso

| Scenario | Descrizione |
|---|---|
| **Safety** | Localizzazione rapida del personale in caso di emergenza (incendio, evacuazione). |
| **Asset Tracking** | Tracciamento in tempo reale di macchinari, attrezzature mediche, merci o veicoli aziendali. |
| **Space Analytics** | Analisi dell'utilizzo degli spazi per ottimizzarne la disposizione. |
| **Accesso e Presenza** | Monitoraggio automatico del transito di persone o oggetti in aree riservate. |

---

## Architettura

Il sistema Ally segue un'architettura distribuita progettata per garantire bassa latenza e scalabilità. L'integrazione tra i layer di percezione, edge e applicazione permette un flusso dati fluido e una gestione efficiente del monitoraggio.

<p align="center">
  <img src="./docs/diagrams/Architettura%20di%20Sistema%20Ally.svg" height="1000">
</p>

| Componente | Funzione | Documentazione |
|---|---|---|
| **Tag** | Chip indossabile dal personale o applicabile a oggetti/asset | - |
| **Ancora** | Riceve segnali BLE, applica Kalman e invia via LoRa | [Documentazione Ancora](./AncoraOOP/README.md) |
| **Gateway** | Esegue l'Edge AI (TinyML) e trasmette la telemetria al Server (su UDP, TCP o HTTP) | [Documentazione Gateway](./Gateway_LoRa/README.md) |
| **Server** | Gestisce DB, logica di business e visualizzazione 3D | [Documentazione Server](./server/README.md) |



---

## Hardware

### Micro-controllore: Arduino Nano ESP32
Tutti i nodi del sistema utilizzano l'**Arduino Nano ESP32** con modulo NORA-W106-10B (processore Xtensa Dual-Core 32-bit).

**Perché questa scelta:**
- ✅ Supporto nativo BLE e Wi-Fi
- ✅ Capacità TinyML on-device
- ✅ Alta integrazione con l'ecosistema IoT
- ✅ Fattore di forma compatto e basso costo

---

## Stack di Comunicazione

### BLE Advertising (Tag → Ancora)
- I Tag trasmettono pacchetti broadcast senza connessione persistente
- Le Ancore fungono da ascoltatori passivi
- Libreria **NimBLE** per massimizzare velocità e ridurre il consumo energetico

### LoRa (Ancora → Gateway)
- Basso consumo energetico
- Natura plug & play
- Superiore resistenza alle interferenze rispetto al Wi-Fi in ambienti industriali

### Triplo Protocollo di Telemetria (Gateway → Server)
Il backend espone tre interfacce di rete in parallelo per l'ingestione dati, permettendo al Gateway di adattarsi a qualsiasi restrizione di rete (Protocol Fallback):
- **UDP (Porta 5555):** Standard di riferimento per l'IoT. Garantisce massima velocità e minima latenza, tollerando l'occasionale perdita di pacchetti.
- **TCP Socket (Porta 5555):** Flusso persistente che assicura l'affidabilità della consegna (zero packet loss) mantenendo una latenza estremamente ridotta.
- **HTTP REST (`/api/telemetry`):** Endpoint POST standard, ideale per penetrare firewall aziendali restrittivi che bloccano il traffico socket, o per future integrazioni software di terze parti.

### HTTPS & WSS (Server ↔ Client Web)
- Comunicazione cifrata tramite certificati SSL auto-firmati generati on-the-fly.
- **WebSocket Secure (WSS)** per il flusso real-time bidirezionale.
- L'ambiente isolato e sicuro è un requisito obbligatorio per abilitare i `SharedArrayBuffer` necessari all'engine Godot sul Web.

---

## Algoritmi e Intelligenza Artificiale

### Filtro di Kalman (Ancore)
Stabilizza le letture RSSI tramite un algoritmo ricorsivo che:
1. **Predice** la posizione logica del segnale
2. **Corregge** iterativamente l'errore di stima
3. Restituisce una distanza stabile anche in presenza di forti fluttuazioni ambientali

### TinyML + Knowledge Distillation (Gateway)
Il modello di localizzazione viene eseguito direttamente sul Gateway tramite **TensorFlow Lite for Microcontrollers**, ottimizzando le risorse tramite un processo di distillazione della conoscenza:

*   **Teacher Model**: Modello complesso addestrato offline per massimizzare l'accuratezza.
*   **Student Model**: Versione ottimizzata e "distillata" per l'esecuzione on-device.
*   **Inferenza**: Classificazione binaria per determinare la presenza del Tag nell'area.

**Pipeline del modello Student:**
*   **Input**: Vettore RSSI filtrato dalle 4 Ancore della stanza.
*   **Elaborazione**: Analisi della distribuzione di potenza del segnale.
*   **Output**: Decisione logica (Dentro/Fuori).

---

## Backend e Sicurezza

Il server rappresenta il punto di orchestrazione centrale del sistema Ally. Gestisce la persistenza dei dati spaziali e agisce da **Gatekeeper** di sicurezza per le connessioni in ingresso.

<p align="center">
  <img src="./docs/diagrams/entity_device_database.svg" width="600">
</p>

**Logica di Processamento e Persistenza:**
1.  **Device Tracking (Smart-Upsert):** Acquisizione del MAC Address tramite protocolli paralleli (**UDP, TCP o HTTP POST**). Il sistema centralizza l'input: se il dispositivo è già tracciato, aggiorna posizione e timestamp; se è nuovo, inizializza il record prevenendo duplicati e race condition (grazie al lock ottimistico sul DB).
2.  **Room Configuration:** Salvataggio delle trasformazioni geometriche (X, Y, Z, Scala) delle stanze del Digital Twin, utilizzando l'etichetta come Primary Key per un legame diretto tra motore grafico e JPA.
3.  **Privilege Elevation (JWT):** Le modifiche strutturali alla mappa sono protette. Il server accetta comandi di scrittura (come lo spostamento di un'aula) solo da sessioni WebSocket autenticate tramite **JSON Web Token**, declassando di default tutti gli altri utenti a osservatori in sola lettura (Guest).

## Interfaccia Utente e Visualizzazione

Il sistema Ally offre due modalità di interazione distinte e integrate, progettate per fornire sia una panoramica analitica che una rappresentazione immersiva dei dati.

### Digital Twin 3D (Palantìr)
*   **Engine & Runtime:** Visualizzazione live sviluppata in **Godot Engine** ed eseguita nativamente nel browser tramite **WebAssembly (WASM)**.
*   **Funzionalità:** Fornisce una ricostruzione dinamica dell'ambiente, accessibile alla rotta dedicata `/palantir`.
*   **Sincronizzazione Live:** I marker si muovono istantaneamente sulla mappa grazie allo stream WebSocket `/ws/updates`, che invia sia il "Full State Sync" iniziale che gli aggiornamenti in tempo reale.
*   **Gestione Ruoli (Admin/Guest):** L'utente standard visualizza l'ambiente in sola lettura. Un amministratore autenticato può modificare dinamicamente il layout spaziale con invio in broadcast immediato a tutti i client connessi.
*   **Modellazione:** Ambienti e asset realizzati in **Blender** con l'ausilio di *Archmesh* per una fedele ricostruzione architettonica.

### Web Dashboard
*   **Monitoraggio Tabellare:** Interfaccia web moderna (rotta `/home`) per la visualizzazione dinamica dei dati: MAC Address, posizione corrente e timestamp.
*   **Ottimizzazione WebSocket:** Sfrutta il canale `/ws/dashboard` per ricevere notifiche push di refresh, garantendo dati sempre aggiornati senza ricaricare la pagina.
*   **Gestione Avanzata:** Include strumenti di ricerca filtrata.

---

##  Architettura e Flussi di Sistema (Deep Dive)

Per un'analisi tecnica approfondita del backend, della topologia di rete e della gestione della persistenza dati, è disponibile la documentazione tecnica dedicata con i relativi schemi architetturali:

👉 **[Consulta la Documentazione Tecnica Avanzata](./docs/README.md)**

*All'interno troverai:*
*   **Deployment Map:** Topologia fisica e protocolli di trasporto.
*   **Sequence Diagram:** Ciclo di vita del dato e flussi temporali.
*   **System Architecture:** Visione d'insieme e interconnessione dei layer Perception, Edge e Application.
*   **Database Design:** Logica di Smart-Upsert su MariaDB.
*   **WebSocket Strategy:** Orchestrazione dei canali di streaming real-time.


---

## Design Principles

Il sistema Ally è stato architettato seguendo quattro principi cardine:
- **Low Latency & Multi-Protocol** — Inferenza edge e supporto nativo simultaneo a UDP, TCP e HTTP per minimizzare i tempi di risposta e aggirare blocchi di rete (Firewall).
- **State Consistency** — Gestione centralizzata dello stato tramite logica differenziale e pattern Smart-Upsert sul database.
- **Loose Coupling** — Comunicazione asincrona e disaccoppiata tra i componenti fisici (BLE, LoRa) e i layer di trasporto (Network Layer, WebSocket).
- **Scalability-Oriented** — Architettura modulare a tre layer, progettata per estendere facilmente il numero di stanze e tag monitorati.
- **Secure By Design** — Nessuna mutazione di stato persistente consentita senza validazione crittografica (JWT) lato server, con segregazione rigorosa dei ruoli (Guest vs Admin).
  
---- **Low Latency First** — Utilizzo di UDP e inferenza edge per minimizzare i tempi di risposta tra rilevamento fisico e rendering 3D.
- **State Consistency** — Gestione centralizzata dello stato tramite logica differenziale e pattern Smart-Upsert sul database.
- **Loose Coupling** — Comunicazione asincrona e disaccoppiata tra i componenti (BLE, LoRa, UDP, WebSocket).

## Punti di Forza

-  **Semplicità architetturale** — ogni componente ha un ruolo ben definito
-  **Efficienza energetica** — BLE advertising e LoRa minimizzano il consumo nei nodi periferici
-  **Intelligenza distribuita** — il modello AI gira sul Gateway, riducendo latenza e traffico verso il Server
-  **Doppia interfaccia** — dashboard 3D immersiva + web dashboard testuale
-  **Deployment Automatizzato** — Script bash di orchestrazione (`init.sh`) per provisioning del Database, generazione dei certificati SSL e iniezione dinamica delle configurazioni.

---

## Team

L'architettura del sistema e l'integrazione tra i layer (Perception, Edge, Application) sono state progettate per garantire una pipeline di dati consistente, a bassa latenza e in tempo reale, dai sensori fisici fino alla visualizzazione finale.

- **Lorenzo Calogero Amico** — Edge Layer (Ancora & Gateway) & Hardware Testing
- **Marco Cunsolo** — Digital Twin 3D (Godot), BLE Perception & Core Edge Logic
- **Emiliano Di Fazio** — QA Testing, Research & Project Reporting
- **Kim Joy Randazzo** — Edge Layer (Ancora & Gateway) & Hardware Testing
- **Santo Alessandro Sciacca** — System Architecture, Backend Infrastructure & Real-Time Integration
