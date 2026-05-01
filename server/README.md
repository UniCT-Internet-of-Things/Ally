# Ally — Application Layer & Server Orchestrator

Questo server rappresenta l'Application Layer del sistema **Ally**, agendo come orchestratore centrale per la nostra soluzione di tracciamento indoor. Elabora i segnali radio (RSSI) per monitorare il personale all'interno di ambienti universitari o industriali.



## Caratteristiche Principali

- **Ricezione Dati UDP (Porta 5555):** Ricezione rapida e a bassa latenza dei frame JSON dai Gateway tramite datagrammi UDP, ottimizzata per il tracking in tempo reale.
- **Smart Persistence (Upsert):** MariaDB utilizza il MAC Address come Chiave Primaria, aggiornando automaticamente i record esistenti per prevenire duplicati.
- **Logica Differenziale:** Gestione intelligente dell'"uscita dalla stanza" tramite indici negativi (es. -393 per segnalare l'uscita dalla Stanza 393), con prevenzione integrata delle race-condition.
- **WebSocket Dual-Channel:** Gestione intelligente delle connessioni per separare il traffico ed evitare loop di ricaricamento:
    - `/ws/updates`: Canale dedicato a Godot. Invia la Sincronizzazione dello Stato (posizioni attuali nel DB) e i dati live.
    - `/ws/dashboard`: Canale dedicato alla UI web. Invia solo notifiche di aggiornamento.
- **API REST:** Endpoint dedicati per l'integrazione del sistema e il recupero dei dati.
- **UI Moderna:** Dashboard pulita con ricerca filtrata, rilevamento stato online/offline e visualizzazione dinamica.
- **Digital Twin 3D (Palantìr):** Visualizzazione tridimensionale live integrata tramite engine Godot (WebGL/WASM), accessibile direttamente dalla dashboard.



## Architettura di Sistema
#### Modello Ally a tre livelli:
    1. Perception Layer (Hardware): Tag BLE indossabili.
    2. Edge Layer (Gateway/Ancore): Filtraggio dati (Kalman) e classificazione (Edge AI).
    3. Application Layer (Spring Boot): Questo server, che gestisce la persistenza a database e la distribuzione dei dati verso la Dashboard Web e il Digital Twin 3D.

## Requisiti Tecnici

- **OS:** Fedora Linux (Consigliato), macOS, o Windows.
- **Java:** Versione 21 (LTS) o superiore.
- **Framework:** Spring Boot 4.0.3.
- **Database:** MariaDB / MySQL.
- **Build Tool:** Maven.
- **3D Runtime:** Browser con supporto WebAssembly (per la visualizzazione Palantìr).

---

## Setup e Installazione

> [!WARNING]
> **Attenzione per gli utenti Windows:** 
> > 
> > - **Terminale richiesto:** Windows non esegue nativamente i file `.sh`. Per lanciare gli script, **NON** usare CMD o PowerShell. Utilizza esclusivamente **Git Bash** (che hai già nel PC se hai installato Git for Windows).
> >
> > - **Utenti XAMPP:** Se lo script `init.sh` non riesce a creare il database, assicurati che il modulo MySQL sia *Startato* nel pannello di XAMPP. 
> > *Inoltre* , devi aggiungere il percorso di MySQL (solitamente `C:\xampp\mysql\bin`) alle **Variabili d'ambiente** di Windows (nella variabile di sistema `Path`). Ricorda di chiudere e riaprire Git Bash dopo la modifica.

### 🚀 Setup Rapido (Consigliato)

Sono stati predisposti degli script Bash per automatizzare la configurazione del database e del server.

> [!NOTE]
> Lo script `init.sh` va eseguito **solo la prima volta** per configurare l'ambiente. Per accendere il server in tutte le sessioni successive, basterà utilizzare `run.sh`.

**1. Assegna i permessi di esecuzione agli script (Solo Linux/macOS):**
```
chmod +x init.sh run.sh
```

**2. Inizializzazione Ambiente (Da eseguire solo la prima volta):**
Questo script creerà il database, l'utente MariaDB e configurerà automaticamente il file `application.properties`.
```
./init.sh
```

**3. Avvio Quotidiano:**
Per accendere il server basterà lanciare:
```
./run.sh
```


<details>
<summary><b>🛠️ Clicca qui per il Setup Manuale (Senza script automatici)</b></summary>


**1. Preparazione del Database**

Entra in MariaDB e lancia i seguenti comandi:
```
CREATE DATABASE YOUR_DATABASE_NAME;
CREATE USER 'YOUR_NAME'@'localhost' IDENTIFIED BY 'YOUR_PASSWORD';
GRANT ALL PRIVILEGES ON YOUR_DATABASE_NAME.* TO 'YOUR_NAME'@'localhost';
FLUSH PRIVILEGES;
```

**2. Configurazione**

Assicurati che il file `src/main/resources/application.properties` rifletta le tue credenziali del database:
```
spring.datasource.url= jdbc:mariadb://localhost:3306/YOUR_DATABASE_NAME
spring.datasource.username= YOUR_NAME
spring.datasource.password= YOUR_PASSWORD
```

**3. Avvio del Server**

Naviga nella root del progetto (dove si trova il `pom.xml`) ed esegui:
```
./mvnw clean spring-boot:run
```

</details>

---

### 📡 Testing Hardware
Per simulare un Gateway che invia dati via UDP al server, esegui questo comando nel terminale:
```
echo '{"MAC":"AA:BB:CC:DD:EE:FF", "stanza":393}' | nc -w 1 -u localhost 5555
```
> [!TIP]
> Prova a lanciare il comando UDP più volte cambiando il numero della stanza. Vedrai la **Web Dashboard** effettuare un refresh della tabella, mentre la **Mappa 3D** (se aperta) sposterà il marker istantaneamente grazie alla sincronizzazione WebSocket dedicata, senza ricaricare la pagina.

## Endpoint API & WebSocket

| Servizio            | Protocollo | URL                   | Descrizione                              |
| :------------------ | :--------- | :-------------------- | :--------------------------------------- |
| **Web Dashboard** | `HTTP`     | `/home`               | Visualizzazione dati tabellare.          |
| **Mappa 3D** | `HTTP`     | `/palantir`           | Digital Twin 3D (Palantìr).              |
| **API JSON (Tutti)**| `REST`     | `/api/devices`        | Lista completa dispositivi.              |
| **API JSON (Singolo)**| `REST` | `/api/devices/{MAC}` | Dettagli e ultimo stato di uno specifico MAC address.             |
| **WS Full State** | `WS`       | `/ws/updates`         | Sincronizzazione + Live (Usato da Godot).          |
| **WS Live Only** | `WS`       | `/ws/dashboard`       | Solo notifiche (Usato dalla UI).         |

## Sicurezza & Integrità

- **Anti-SQL Injection:** Gestita nativamente tramite Prepared Statements di Spring Data JPA.
- **Protezione XSS:** Escaping HTML automatico fornito dai template Thymeleaf.
- **Policy CORS:** Abilitata (@CrossOrigin) per consentire l'integrazione fluida con Godot WebAssembly.
- **Integrità Dati:** I vincoli di unicità sul MAC address prevengono l'inquinamento del database.
- **Validazione MAC:** Filtro Regex integrato nel servizio UDP per scartare pacchetti malformati o corrotti.
- **WebSocket Isolation:** Separazione dei canali di comunicazione per ottimizzare il traffico dati e prevenire i loop di ricaricamento delle pagine.

---

*System Architecture, Backend Orchestration, Data Persistence design e schemi architetturali (SVG) a cura di [Santo Alessandro Sciacca](https://www.github.com/Gamessmile).*