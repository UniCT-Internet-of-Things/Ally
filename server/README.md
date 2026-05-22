# Ally — Application Layer & Server Orchestrator

Questo server rappresenta l'Application Layer del sistema **Ally**, agendo come orchestratore centrale per la nostra soluzione di tracciamento indoor. Elabora i segnali radio (RSSI) per monitorare il personale all'interno di ambienti universitari o industriali.



## Caratteristiche Principali

- **Ingestione Dati Multi-Protocollo (UDP/TCP/HTTP):** Supporto simultaneo alla ricezione dei frame JSON tramite datagrammi UDP (porta 5555), socket TCP stream (porta 5555) ed endpoint REST HTTP POST (`/api/telemetry`), garantendo massima flessibilità, resilienza e tolleranza ai blocchi di rete.
- **Smart Persistence (Upsert):** MariaDB utilizza chiavi primarie intelligenti (MAC Address per i Tag, Etichetta per le stanze) per aggiornare automaticamente i record e prevenire duplicati, mantenendo coerente il Digital Twin.
- **Logica Differenziale:** Gestione intelligente dell'"uscita dalla stanza" tramite indici negativi (es. -393 per segnalare l'uscita dalla Stanza 393), con prevenzione integrata delle race-condition.
- **Sicurezza JWT e Ruoli (Admin/Guest):** Autenticazione tramite JSON Web Token (JWT) per proteggere le operazioni critiche. Gli utenti Guest visualizzano la mappa in sola lettura, mentre gli Admin possono alterare la disposizione spaziale.
- **WebSocket Secure (WSS) Dual-Channel:** Gestione intelligente e sicura delle connessioni per separare il traffico ed evitare loop di ricaricamento:
    - `/ws/updates`: Canale dedicato a Godot. Invia la Sincronizzazione dello Stato (Full State Sync) e funge da *Gatekeeper* per i comandi di scrittura (es. `move_room`).
    - `/ws/dashboard`: Canale dedicato alla UI web. Invia solo notifiche leggere di aggiornamento.
- **API REST in HTTPS:** Tutti gli endpoint viaggiano su protocollo cifrato tramite SSL, requisito obbligatorio per sbloccare i `SharedArrayBuffer` necessari all'esecuzione di Godot su WebAssembly.
- **Digital Twin 3D (Palantìr):** Visualizzazione tridimensionale live integrata tramite engine Godot (WebGL/WASM), accessibile direttamente dalla dashboard.



## Architettura di Sistema
#### Modello Ally a tre livelli:
    1. Perception Layer (Hardware): Tag BLE indossabili.
    2. Edge Layer (Gateway/Ancore): Filtraggio dati (Kalman) e classificazione (Edge AI).
    3. Application Layer (Spring Boot): Questo server, che gestisce la persistenza a database e la distribuzione dei dati verso la Dashboard Web e il Digital Twin 3D.

## Requisiti Tecnici

- **OS:** Fedora Linux (Consigliato), macOS, o Windows.
- **Java:** Versione 21 (LTS) o superiore (incluso tool `keytool` per certificati SSL).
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

Sono stati predisposti degli script Bash per automatizzare la configurazione del database, la generazione dei certificati SSL e del server.

> [!NOTE]
> Lo script `init.sh` va eseguito **solo la prima volta** per configurare l'ambiente. È interattivo: ti chiederà i parametri essenziali (nome DB, credenziali, password admin) suggerendoti dei valori di default (es. `ally_db`, password SSL `password`). Per accendere il server in tutte le sessioni successive, basterà utilizzare `run.sh`.

**1. Assegna i permessi di esecuzione agli script (Solo Linux/macOS):**
<pre><code>chmod +x init.sh run.sh</code></pre>

**2. Inizializzazione Ambiente (Da eseguire solo la prima volta):**
Questo script creerà il database, l'utente MariaDB, il Keystore SSL (`ally.p12`) e configurerà automaticamente il file `application.properties` con i dati inseriti.
<pre><code>./init.sh</code></pre>

**3. Avvio Quotidiano:**
Per accendere il server basterà lanciare:
<pre><code>./run.sh</code></pre>

<details>
<summary><b>🛠️ Clicca qui per il Setup Manuale (Senza script automatici)</b></summary>

Se preferisci non usare gli script, puoi configurare tutto manualmente seguendo questi passi:

**1. Preparazione del Database**
Entra nel tuo client MariaDB/MySQL e lancia i seguenti comandi, sostituendo i valori in maiuscolo con le tue credenziali:
<pre><code>CREATE DATABASE YOUR_DATABASE_NAME;
CREATE USER 'YOUR_NAME'@'localhost' IDENTIFIED BY 'YOUR_PASSWORD';
GRANT ALL PRIVILEGES ON YOUR_DATABASE_NAME.* TO 'YOUR_NAME'@'localhost';
FLUSH PRIVILEGES;</code></pre>

**2. Generazione Certificato SSL**
Il motore 3D su browser necessita di un ambiente isolato e sicuro (HTTPS). Devi generare un file Keystore PKCS12. Dalla root del progetto, usa il tool `keytool` (incluso in Java):
<pre><code>keytool -genkeypair -alias ally -keyalg RSA -keysize 2048 -storetype PKCS12 -keystore src/main/resources/ally.p12 -validity 3650 -storepass "password" -dname "CN=localhost, OU=Development, O=Ally, L=Localhost, ST=Local, C=IT"</code></pre>

*Personalizzazione:* Puoi modificare il parametro `-storepass` con la password che preferisci, e i parametri identificativi in `-dname` (`CN`=Nome/Dominio, `OU`=Unità Organizzativa, `O`=Organizzazione, `C`=Paese). Per la documentazione ufficiale dei parametri, consulta la [guida Oracle a Keytool](https://docs.oracle.com/en/java/javase/21/docs/specs/man/keytool.html).

**3. Configurazione application.properties**
Il progetto include già un file `src/main/resources/application.properties` con dei valori di default. Aprilo e aggiorna **solo i campi necessari** (Credenziali DB, ed eventualmente le password SSL/Admin se hai deciso di cambiarle):
<pre><code># [ ... altre configurazioni predefinite (non toccare) ... ]

# Connessione MariaDB (INSERISCI I TUOI DATI)
spring.datasource.url=jdbc:mariadb://localhost:3306/YOUR_DATABASE_NAME
spring.datasource.username=YOUR_NAME
spring.datasource.password=YOUR_PASSWORD

# Configurazione Sicurezza (Modifica solo se hai cambiato la password nel keytool)
server.ssl.key-store-password=password

# Sicurezza Dashboard (La password per spostare le stanze in Palantìr)
ally.admin.password=admin</code></pre>

**4. Avvio del Server**
Naviga nella root del progetto (dove si trova il `pom.xml`) ed esegui:
<pre><code>./mvnw clean spring-boot:run</code></pre>

</details>

---

### 📡 Testing Hardware
Per simulare un Gateway che invia dati al server, puoi testare i tre protocolli supportati direttamente dal terminale:

**Opzione A: Test tramite HTTP POST (REST API)**
```
curl -X POST -H "Content-Type: application/json" -d '{"mac":"AA:BB:CC:DD:EE:FF", "stanza":393}' https://localhost:8443/api/telemetry -k
```

**Opzione B: Test tramite TCP Socket**
```
echo '{"mac":"AA:BB:CC:DD:EE:FF", "stanza":393}' | nc -w 1 localhost 5555 
```

**Opzione C: Test tramite UDP Datagram**
```
echo '{"mac":"AA:BB:CC:DD:EE:FF", "stanza":393}' | nc -w 1 -u localhost 5555
```

> [!TIP]
> Prova a lanciare uno dei comandi di test più volte cambiando il numero della stanza o il MAC. Vedrai la **Web Dashboard** effettuare un refresh della tabella, mentre la **Mappa 3D** (se aperta) sposterà il marker istantaneamente grazie alla sincronizzazione WebSocket dedicata, senza ricaricare la pagina.
## Endpoint API & WebSocket

| Servizio            | Protocollo | URL                   | Descrizione                              |
| :------------------ | :--------- | :-------------------- | :--------------------------------------- |
| **Web Dashboard**   | `HTTPS`    | `/home`               | Visualizzazione dati tabellare.          |
| **Mappa 3D**        | `HTTPS`    | `/palantir`           | Digital Twin 3D (Palantìr).              |
| **Autenticazione**  | `REST`     | `/api/login`          | (POST) Rilascia Token JWT per Admin.     |
| **Inbound Telemetry** | `REST`     | `/api/telemetry`      | (POST) Ricezione dati telemetria da Gateway. |
| **API JSON (Tutti)**| `REST`     | `/api/devices`        | Lista completa dispositivi.              |
| **API JSON (Singolo)**| `REST`   | `/api/devices/{MAC}`  | Dettagli e ultimo stato di un MAC.       |
| **WSS Full State**  | `WSS`      | `/ws/updates`         | Sync + Live (Godot) e Scrittura Admin.   |
| **WSS Live Only**   | `WSS`      | `/ws/dashboard`       | Solo notifiche (Usato dalla UI web).     |

## Sicurezza, Integrità & Architettura Avanzata

L'infrastruttura di Ally è stata blindata implementando pattern di sicurezza, resi necessari dall'interazione bidirezionale e dall'esecuzione di motori grafici pesanti sul web.

### 🔒 Crittografia e Accesso
- **Transport Layer Security (TLS/SSL):** Tutto il traffico HTTP e WebSocket è obbligatoriamente cifrato (HTTPS/WSS) tramite un keystore crittografico PKCS12 auto-generato (`ally.p12`). Nessuna connessione in chiaro è accettata dal server.
- **Isolamento Cross-Origin & SharedArrayBuffer:** L'abilitazione dell'HTTPS e degli header CORS (`@CrossOrigin`) è stata ingegnerizzata appositamente per rendere l'ambiente `cross-origin-isolated`. Questo è un requisito stringente dei browser moderni per abilitare l'uso dei `SharedArrayBuffer` e del multithreading nativo richiesti dall'engine WebAssembly di Godot.
- **Role-Based Access Control (JWT):** Implementazione di un sistema di Privilege Elevation. L'accesso base ai socket garantisce solo lo status di *Guest* (Sola Lettura). Per inviare payload distruttivi o di scrittura (come il comando `move_room`), il client deve validare la sessione trasmettendo un JSON Web Token a 256-bit firmato dal server (`AuthService`).

### 🛡️ Protezione Dati e Concorrenza
- **Thread-Safe WebSocket Pooling:** Le sessioni WebSocket attive (sia Guest che Admin) sono gestite tramite `CopyOnWriteArraySet`. Questa struttura dati concorrente previene nativamente le `ConcurrentModificationException` durante i cicli di broadcast intensivi scaturiti dai flussi di telemetria ad alta frequenza.
- **Anti-SQL Injection & XSS:** Sanificazione totale degli input garantita dall'utilizzo esclusivo di Prepared Statements (Spring Data JPA) per le query al database MariaDB, ed escaping HTML automatico gestito dai template Thymeleaf per la renderizzazione della Dashboard.
- **Drop Policy dei Pacchetti:** Il dispatcher WebSocket funge da "ghigliottina": qualsiasi payload JSON formattato in modo errato o sprovvisto dei permessi JWT necessari viene droppato silenziosamente, stampando un alert lato server e impedendo compromissioni dello stato applicativo.
- **Validazione MAC (Regex):** I moduli di ricezione (REST, TCP e UDP) scartano preventivamente qualsiasi frame il cui campo MAC Address non rispetti lo standard hardware IEEE 802, prevenendo l'inquinamento del database con dati "sporchi".

---

*System Architecture, Backend Orchestration, Data Persistence design e schemi architetturali (SVG) a cura di [Santo Alessandro Sciacca](https://www.github.com/Gamessmile).*