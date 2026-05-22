# Gateway LoRa

Gateway centrale per il sistema di **localizzazione indoor BLE/LoRa**. Riceve i pacchetti LoRa inviati dalle ancore AncoraOOP, aggrega i valori RSSI per tag BLE e stanza, inferisce la posizione tramite una **rete neurale TensorFlow Lite** embedded e notifica un server remoto via **HTTPS, TCP o UDP in formato JSON**.

---

## Indice

- [Gateway LoRa](#gateway-lora)
  - [Indice](#indice)
  - [Architettura](#architettura)
  - [Hardware richiesto](#hardware-richiesto)
  - [Dipendenze software](#dipendenze-software)
  - [Installazione con PlatformIO](#installazione-con-platformio)
    - [Prerequisiti](#prerequisiti)
    - [1. Clona o estrai il progetto](#1-clona-o-estrai-il-progetto)
    - [2. Apri in VS Code](#2-apri-in-vs-code)
    - [3. Compila il firmware](#3-compila-il-firmware)
    - [4. Carica sul dispositivo](#4-carica-sul-dispositivo)
    - [5. Apri il monitor seriale](#5-apri-il-monitor-seriale)
  - [Configurazione iniziale](#configurazione-iniziale)
    - [Caratteristiche GATT da scrivere](#caratteristiche-gatt-da-scrivere)
      - [Scelta Protocollo comunicazione](#scelta-protocollo-comunicazione)
    - [Avvio in modalità MESSAGGIO](#avvio-in-modalità-messaggio)
  - [Modalità operative](#modalità-operative)
    - [`CONFIGURAZIONE`](#configurazione)
    - [`MESSAGGIO`](#messaggio)
  - [Inferenza con rete neurale](#inferenza-con-rete-neurale)
    - [Parametri del modello](#parametri-del-modello)
    - [Comportamento](#comportamento)
  - [Formato dei messaggi](#formato-dei-messaggi)
  - [Reset e riconfigurazione](#reset-e-riconfigurazione)
    - [Da modalità `CONFIGURAZIONE`](#da-modalità-configurazione)
    - [Da modalità `MESSAGGIO`](#da-modalità-messaggio)
  - [Struttura del progetto](#struttura-del-progetto)
  - [Relazione con il progetto AncoraOOP](#relazione-con-il-progetto-ancoraoop)

---

## Architettura

```
┌─────────────────────────────────────────────────────────────────┐
│                      Arduino Nano ESP32 (Gateway)               │
│                                                                 │
│  ┌──────────────┐    ISR/Queue    ┌──────────────────────────┐  │
│  │ LoraManager  │ ─────────────► │  createInstances (Task)  │   │
│  │ onReceive()  │  loraMessage   │  writeOnVector()         │   │
│  │ CRC check    │                └────────────┬─────────────┘   │
│  └──────────────┘                             │                 │
│                                               ▼                 │
│  ┌──────────────┐               ┌─────────────────────────┐     │
│  │  BleManager  │               │  MACContainer (vector)  │     │
│  │ (config only)│               │  MAC → [stanze] →       │     │
│  │  NimBLE GATT │               │  anchorRSSI[4]          │     │
│  └──────────────┘               └────────────┬────────────┘     │
│                                              │ ogni 20s         │
│                                              ▼                  │
│                                  ┌───────────────────────┐      │
│                                  │      NNManager        │      │
│                                  │  TFLite predict()     │      │
│                                  │  input:  rssi[4]      │      │
│                                  │  output: prob ∈ [0,1] │      │
│                                  └───────────┬───────────┘      │
│                                              │ UDP/ TCP / HTTP  |
                                               |        JSON      │
└──────────────────────────────────────────────┼──────────────────┘
                                               ▼
                                    ┌─────────────────────┐
                                    │   Server remoto      │
                                    │  { MAC, stanza: ±N } │
                                    └─────────────────────┘
```

**Flusso dati:**
1. Le ancore inviano pacchetti LoRa con `MAC` del tag BLE e `RSSI normalizzato`.
2. Il gateway riceve i pacchetti in un ISR, li accoda e li scrive in un vettore di `MACContainer`.
3. Ogni 20 secondi, `NNManager` cicla su tutti i tag tracciati, esegue l'inferenza TFLite per ogni stanza, e invia il risultato al server via UDP.
4. Un valore `room` **positivo** significa che il tag è dentro la stanza; **negativo** che ne è uscito.

---

## Hardware richiesto

| Componente | Dettagli |
|---|---|
| **Board** | Arduino Nano ESP32 |
| **Modulo LoRa** | Integrato nella IoTBoard (SPI) |
| **Display** | OLED SSD1306 I²C (128×64) |
| **Rete Wi-Fi** | Necessaria per l'invio HTTPS/TCP/UDP al server |

> Il gateway usa la libreria [IoTBoard-Library](https://github.com/UniCT-Internet-of-Things/IoTBoard-Library) dell'Università di Catania.

---

## Dipendenze software

Gestite automaticamente da PlatformIO tramite `platformio.ini`:

| Libreria | Versione | Scopo |
|---|---|---|
| `Adafruit GFX Library` | ^1.11.9 | Grafica base display |
| `Adafruit SSD1306` | ^2.5.7 | Driver OLED |
| `IoTBoard-Library` | latest (GitHub) | HAL per la board |
| `EloquentTinyML` | 2.4.0 (GitHub) | Inferenza TensorFlow Lite |
| `RadioLib` | ^6.4.2 | Stack radio LoRa |
| `NimBLE-Arduino` | ^1.4.1 | Stack BLE (configurazione) |
| `ArduinoJson` | ^7.2.2 | Serializzazione payload UDP |
| `AsyncTCP` | ^3.4.10 | Comunicazione TCP asincrona |

---

## Installazione con PlatformIO

### Prerequisiti

- [Visual Studio Code](https://code.visualstudio.com/)
- Estensione [PlatformIO IDE](https://platformio.org/install/ide?install=vscode)
- Oppure PlatformIO Core (CLI): `pip install platformio`

### 1. Clona o estrai il progetto

```bash
git clone https://github.com/Marc0-dev/Ally.git
cd Gateway_LoRa
```

### 2. Apri in VS Code

```bash
code .
```

PlatformIO rileverà automaticamente `platformio.ini` e scaricherà tutte le dipendenze al primo build.

### 3. Compila il firmware

**Via IDE:** clicca sul pulsante ✓ *Build* nella barra inferiore di PlatformIO.

**Via CLI:**

```bash
pio run
```

### 4. Carica sul dispositivo

Collega l'Arduino Nano ESP32 via USB, poi:

**Via IDE:** clicca sul pulsante → *Upload*.

**Via CLI:**

```bash
pio run --target upload
```

### 5. Apri il monitor seriale

```bash
pio device monitor
```

Il monitor si apre a **115200 baud**. Alla prima accensione il gateway avvia la modalità di configurazione BLE.

---

## Configurazione iniziale

La configurazione avviene **via Bluetooth** usando qualsiasi app BLE ad esempio nRF Connect. Il gateway si avverte come `ESP32_Config`.

### Caratteristiche GATT da scrivere

| Caratteristica | UUID | Tipo | Descrizione |
|---|---|---|---|
| **ID Gateway** | `beb5483e-...` | `uint8` | Indirizzo LoRa del gateway (es. `10`) |
| **Server IP** | `3e41a86c-...` | `string` | IP del server (es. `192.168.1.100`) |
| **Port** | `401e36ef-...` | `int` | Porta del server (Verificare tabella sottostante) |
| **SSID** | `a5fa6882-...` | `string` | Nome rete Wi-Fi |
| **Password** | `fb9376ea-...` | `string` | Password rete Wi-Fi |
| **Protocollo** | `74a11120-...` | `int` | Scelta Protocollo Comunicazione |

#### Scelta Protocollo comunicazione

| Valore | Descrizione | Porta |
|---|---|---|
|1|HTTPS|8443|
|2|TCP|5555|
|3|UDP|5555|

I valori vengono salvati nella **NVS** (Non-Volatile Storage) dell'ESP32. Al riavvio successivo la configurazione verrà caricata automaticamente.

### Avvio in modalità MESSAGGIO

Dopo aver scritto i parametri via BLE, premi **BTN1**: il gateway spegnerà il BLE (liberando memoria), si connetterà al Wi-Fi, caricherà la rete neurale e inizierà ad ascoltare su LoRa.

---

## Modalità operative

Il gateway ha due stati principali:

### `CONFIGURAZIONE`
- Display: `GATEWAY... / MOD: CONFIG BLE`
- BLE attivo, in attesa di parametri via GATT
- LoRa non ancora avviato

### `MESSAGGIO`
- Display: `GATEWAY / MOD: ASCOLTO`
- BLE spento, Wi-Fi connesso
- LoRa in ascolto continuo (callback ISR `onLoraReceive`)
- Ogni **20 secondi**: inferenza NN su tutti i dispositivi tracciati + invio HTTPS/TCP/UDP

---

## Inferenza con rete neurale

Il modello TensorFlow Lite è embedded nel file `include/model.h` come array C.

### Parametri del modello

| Parametro | Valore |
|---|---|
| **Input** | 4 float — `anchorRSSI[0..3]` (RSSI normalizzato da ciascuna ancora) |
| **Output** | 1 float — probabilità presenza nella stanza `[0.0, 1.0]` |
| **Soglia decisione** | `≥ 0.6` → tag presente nella stanza |
| **Arena TFLite** | 3000 byte |

### Comportamento

Ogni ciclo da 20s, per ogni tag tracciato e per ogni stanza associata:
- Se `predict(rssi[4]) >= 0.6` → `SendToServer(MAC, +stanza)` (presente)
- Se `predict(rssi[4]) < 0.6` → `SendToServer(MAC, -stanza)` (assente)
- I dati RSSI vengono azzerati dopo ogni inferenza

I tag non aggiornati da più di **5 secondi** (`TIMEOUT`) vengono rimossi dalla lista e notificati come usciti da tutte le stanze.

---

## Formato dei messaggi

Il gateway invia pacchetti HTTPS/UDP/TCP in formato JSON al server configurato:

```json
{ "MAC": "aa:bb:cc:dd:ee:ff", "stanza": 3 }
```

- `stanza` **positivo** → tag rilevato nella stanza indicata
- `stanza` **negativo** → tag uscito dalla stanza (es. `-3`)

Il server deve essere in ascolto sulla porta configurata durante il setup.

---

## Reset e riconfigurazione

### Da modalità `CONFIGURAZIONE`
Premi **BTN1** per passare direttamente in modalità `MESSAGGIO` senza modificare i parametri.

### Da modalità `MESSAGGIO`
Premi **BTN1**: le preferenze NVS vengono cancellate e il dispositivo si riavvia in modalità `CONFIGURAZIONE` BLE.

---

## Struttura del progetto

```
Gateway_LoRa/
├── include/
│   ├── BleManager.h       # Interfaccia setup/stop BLE
│   ├── Client.h           # Variabili globali Wi-Fi, multi-protocollo e prototipi
│   ├── LoraManager.h      # Strutture dati LoRa, variabili globali condivise
│   ├── MACContainer.h     # Struttura dati per tag BLE (MAC → stanze → RSSI)
│   ├── NNManager.h        # Wrapper TFLite (setup, inferenza, pulizia)
│   └── model.h            # Modello TFLite embedded come array C
├── src/
│   ├── main.cpp           # Entry point: macchina a stati, gestione pulsanti
│   ├── BleManager.cpp     # Server GATT NimBLE per configurazione
│   ├── Client.cpp         # Connessione Wi-Fi e invio JSON via HTTPS/TCP/UDP
│   ├── LoraManager.cpp    # ISR ricezione LoRa, coda messaggi, aggregazione RSSI
│   ├── MACContainer.cpp   # Gestione lista stanze per ogni dispositivo BLE
│   └── NNManager.cpp      # Ciclo di inferenza e pulizia dispositivi scaduti
├── lib/                   # Librerie locali (vuota, dipendenze via PlatformIO)
├── test/                  # Test (struttura predisposta)
└── platformio.ini         # Configurazione build PlatformIO
```

---

## Relazione con il progetto AncoraOOP

Questo gateway è progettato per lavorare in coppia con il firmware **[AncoraOOP](../AncoraOOP/)**.

| | AncoraOOP (Ancora) | Gateway_LoRa (Gateway) |
|---|---|---|
| **Ruolo** | Scansiona tag BLE, misura RSSI | Riceve dati, inferisce posizione |
| **Trasmissione** | Invia pacchetti LoRa | Riceve pacchetti LoRa |
| **Configurazione** | Seriale (address, destination, room) | BLE GATT (IP, porta, SSID, ID) |
| **Output** | Pacchetto LoRa (MAC + RSSI norm.) | JSON HTTPS/TCP/UDP al server |
| **NN** | — | TFLite embedded |
