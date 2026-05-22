# Ally — System Architecture & Design (Deep Dive)

Questo documento esplora l'architettura tecnica avanzata del sistema **Ally**, con particolare attenzione all'**Application Layer**, alla gestione dei ruoli (Guest/Admin), ai flussi bidirezionali real-time e all'automazione del deployment.

---

## 🛰️ Topologia di Rete (Deployment Diagram)

Il sistema è strutturato su tre domini logico-fisici distinti per garantire scalabilità, bassa latenza e sicurezza delle operazioni.

![Deployment Diagram](./diagrams/Deployment%20Diagram.svg)

*   **Area Operativa (Edge Layer):** I Tag BLE trasmettono dati RSSI alle Ancore. Queste, tramite protocollo **LoRa** (Plug & Play), inviano i pacchetti al Gateway, che esegue l'inferenza TinyML direttamente sull'edge.
* **Sala Server (Application Layer):** Il cuore del sistema riceve la telemetria tramite un'interfaccia multi-protocollo (**UDP/TCP su Porta 5555** o **HTTP REST**), garantendo l'ottimizzazione dell'overhead o il superamento di restrizioni firewall tramite *Protocol Fallback*. Le connessioni client via WebSocket verso la mappa 3D operano di default in modalità **Guest (Sola Lettura)**. Un meccanismo di **Privilege Elevation tramite JWT** assicura che solo gli utenti autenticati come **Admin** possano apportare modifiche strutturali al sistema.
*   **Area di Visualizzazione (Consumer Layer):** La Dashboard Web e il Digital Twin (Palantìr) comunicano esclusivamente tramite canali sicuri (**HTTPS** e **WSS**), condizione necessaria per sfruttare i `SharedArrayBuffer` nei browser moderni e coprire le comunicazioni.

---

## 🔄 Flussi di Sistema e Sincronizzazione (Sequence Diagram)

Il ciclo di vita del sistema non è una semplice *ingestion* lineare, ma un'architettura interattiva suddivisa in quattro fasi logiche.

![Diagramma di Sequenza](./diagrams/Diagramma%20di%20Sequenza.svg)

1.  **Autenticazione REST:** L'amministratore richiede l'accesso tramite protocollo HTTPS (`/api/login`), ottenendo un Token JWT a 256-bit dal server.
2.  **WSS Handshake & Sync Iniziale:** All'apertura del socket, il server esegue una `SELECT` su MariaDB e invia a chiunque un *Full State Sync* (storico dispositivi e configurazione stanze). Subito dopo, se l'utente possiede il JWT, lo invia per validare la propria sessione, venendo promosso allo status di **Admin**.
3.  **Perception & Edge Processing (Loop Hardware Locale):** Il Tag BLE trasmette in broadcast continui pacchetti di advertising contenenti il valore RSSI grezzo. Le Ancore in ascolto catturano il segnale, applicano il filtro di Kalman per stabilizzare la misurazione e trasmettono via **LoRa** il MAC address e l'RSSI normalizzato. Il Gateway riceve questi frame e li accoda in una struttura dati interna (`MACContainer`) pronta per l'analisi.
4.  **Data Ingestion & State Broadcast (Loop Application):** Ogni 20 secondi, il Gateway esegue la rete neurale (TinyML) sui dati in coda per inferire la presenza nelle stanze e invia l'output al server sfruttando il protocollo di rete più idoneo (**UDP, TCP o HTTP**). Il server centralizza l'input asincrono, salva lo stato aggiornato del dispositivo (Smart-Upsert su MariaDB) e trasmette in broadcast le nuove coordinate a tutti i client in ascolto (Guest e Admin).
5.  **Secure Map Orchestration (Admin Loop):** Se un utente tenta di modificare il layout 3D, il client invia un comando asincrono `move_room`. Il server agisce da *Gatekeeper*: verifica se la sessione corrente appartiene al pool degli Admin validati tramite JWT. In caso affermativo, esegue l'Upsert della stanza su DB e invia un broadcast globale per aggiornare tutte le mappe connesse; in caso contrario, il pacchetto viene scartato per motivi di sicurezza.

---

## 🏗️ Architettura di Sistema

Visione d'insieme dei componenti e delle interconnessioni tra i vari layer del progetto (Perception, Edge e Application), evidenziando la coesistenza di flussi asincroni e privilegi utente.

<p align="center">
  <img src="./diagrams/Architettura%20di%20Sistema%20Ally.svg" height="1000">
</p>

---

## 🗄️ Persistenza e Topologia Dati (Smart-Upsert)

La persistenza è stata ingegnerizzata per mantenere la coerenza assoluta tra i dispositivi fisici rilevati e l'ambiente spaziale tridimensionale.

![Entity Device Database](./diagrams/entity_device_database.svg)

* **Entità Dispositivi (`Device`):** L'indirizzo MAC funge da chiave primaria. La logica di *Smart-Upsert* gestisce i payload telemetrici in entrata indipendentemente dall'interfaccia di trasporto (UDP/TCP/HTTP): se il MAC è già censito, aggiorna la stanza e il timestamp; in caso contrario, crea un nuovo record neutralizzando nativamente potenziali *race condition*.
*   **Entità Spaziali (`RoomConfig`):** Memorizza le trasformazioni geometriche (Posizione e Scala) del Digital Twin, utilizzando l'Etichetta della stanza come Primary Key. Questo permette un salvataggio chirurgico e istantaneo delle configurazioni stabilite dall'Admin.

---

## 🔌 Role-Based WebSocket Dispatching

Il dispatcher WebSocket non funge solo da "tubo" per i dati, ma incorpora un routing intelligente basato sull'autorizzazione.

![WebSocket Dispatching Strategy](./diagrams/WebSocket%20Dispatching%20Strategy.svg)

*   **Endpoint `/ws/dashboard` (Passivo)**: Gestisce notifiche leggere di refresh (`REFRESH_UI`) per la web-app tramite un sistema event-driven, forzando un re-fetch solo quando strettamente necessario.
*   **Endpoint `/ws/updates` (Attivo & Protetto)**: Gestisce il traffico JSON bidirezionale per l'engine Godot. Fornisce i dati di lettura a tutti i client, ma applica una restrizione (Gatekeeper) per le azioni di scrittura: operazioni distruttive o persistenti (come `move_room`) vengono eseguite **esclusivamente** se la sessione corrente è stata marcata come Admin.

---

## 🚀 Automazione e Deployment (`init.sh`)

L'infrastruttura di Ally è stata progettata per garantire un deployment rapido, sicuro e privo di frizioni tramite uno script di inizializzazione bash (`init.sh`). Questo orchestratore si occupa di:

1.  **Provisioning del Database**: Genera ed esegue *on-the-fly* le query SQL per l'istanziazione di MariaDB, configurando gli utenti e i permessi corretti.
2.  **Generazione SSL/TLS**: Utilizza `keytool` per generare automaticamente un certificato auto-firmato (Keystore `PKCS12`), garantendo che il server Spring Boot risponda sulla porta **8443 (HTTPS)**. Questo step è fondamentale per aggirare le restrizioni CORS e abilitare le API avanzate del browser necessarie a Godot.
3.  **Dynamic Configuration Injection**: Popola dinamicamente il file `application.properties` con i parametri forniti dall'utente durante il setup, incluse le credenziali per il database e la password crittografata per l'Admin del Digital Twin.

---

## 🛠️ Stack Tecnologico del Backend
*   **Application Server:** Java Spring Boot.
*   **Database:** MariaDB con Spring Data JPA.
*   **Security:** JSON Web Token (JWT) per Privilege Elevation, SSL/TLS (HTTPS, WSS).
* **Inbound Network:** Multi-protocollo (UDP, TCP, HTTP REST), LoRa, BLE.
---

*System Architecture, Backend Orchestration, Security Design e schemi architetturali a cura di [Santo Alessandro Sciacca](https://www.github.com/Gamessmile).*