# Ancora

Sistema di localizzazione indoor basato su **BLE (Bluetooth Low Energy)** e **LoRa**, progettato per **Arduino Nano ESP32**. Il dispositivo scansiona continuamente tag BLE nelle vicinanze, filtra il segnale RSSI tramite un filtro di Kalman e trasmette i dati di prossimità via LoRa a un gateway centrale.

---

## Indice

- [Architettura](#architettura)
- [Hardware richiesto](#hardware-richiesto)
- [Dipendenze software](#dipendenze-software)
- [Installazione con PlatformIO](#installazione-con-platformio)
- [Configurazione iniziale](#configurazione-iniziale)
- [Formato del pacchetto LoRa](#formato-del-pacchetto-lora)
- [Reset e riconfigurazione](#reset-e-riconfigurazione)
- [Struttura del progetto](#struttura-del-progetto)

---

## Architettura

```
┌──────────────────────────────────────────────────────┐
│                  Arduino Nano ESP32                  │
│                                                      │
│  ┌─────────────┐    Queue     ┌──────────────────┐   │
│  │ BLEScanner  │ ──────────► │  LoraManager     │    │
│  │             │  (RSSI/MAC) │  (Daemon Task)   │    │
│  │ NimBLE scan │             │  LoraSend()      │    │
│  │ Kalman RSSI │             └────────┬─────────┘    │
│  └─────────────┘                      │              │
│                                       │ LoRa packet  │
│  ┌─────────────┐                      ▼              │
│  │DisplayWrapper│           ┌──────────────────┐     │
│  │ OLED SSD1306│            │   LoRa Gateway   │     │
│  └─────────────┘            └──────────────────┘     │
└──────────────────────────────────────────────────────┘
```

Il firmware è strutturato con un pattern **OOP** attorno alla classe base astratta `ComManager`. `LoraManager` ne estende il comportamento, orchestrando lo scanner BLE e la trasmissione LoRa in un task FreeRTOS dedicato.

---

## Hardware richiesto

| Componente | Dettagli |
|---|---|
| **Board** | Arduino Nano ESP32 |
| **Modulo LoRa** | Integrato nella IoTBoard (SPI) |
| **Display** | OLED SSD1306 I²C (128×64) |
| **Tag BLE** | Qualsiasi tag BLE che avverta con nome `ble-tag` |

> La board utilizza la libreria [IoTBoard-Library](https://github.com/UniCT-Internet-of-Things/IoTBoard-Library) dell'Università di Catania, che astrae l'inizializzazione di SPI, display, pulsanti e LoRa.

---

## Dipendenze software

Le dipendenze sono gestite automaticamente da PlatformIO tramite `platformio.ini`:

| Libreria | Versione | Scopo |
|---|---|---|
| `Adafruit GFX Library` | ^1.11.9 | Grafica base display |
| `Adafruit SSD1306` | ^2.5.7 | Driver OLED |
| `IoTBoard-Library` | latest (GitHub) | HAL per la board |
| `NimBLE-Arduino` | ^1.4.1 | Stack BLE leggero |
| `SimpleKalmanFilter` | ^0.1.0 | Filtro RSSI |

---

## Installazione con PlatformIO

### Prerequisiti

- [Visual Studio Code](https://code.visualstudio.com/)
- Estensione [PlatformIO IDE](https://platformio.org/install/ide?install=vscode)
- Oppure PlatformIO Core (CLI): `pip install platformio`

### 1. Clona o estrai il progetto

```bash
git clone https://github.com/Marc0-dev/Ally.git
cd AncoraOOP
```


### 2. Apri in VS Code

```bash
code .
```

PlatformIO rileverà automaticamente il file `platformio.ini` e scaricherà le dipendenze al primo build.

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

Il monitor si apre a **115200 baud**. Alla prima accensione verrà avviata la procedura di configurazione interattiva.

---

## Configurazione iniziale

Al primo avvio (o dopo un reset), il dispositivo entra in modalità **CONFIG** e richiede tre parametri via seriale:

```
Local address: <inserisci l'ID del nodo, es. 1>
Destination:   <inserisci l'ID del gateway, es. 10>
Room:          <inserisci il numero della stanza, es. 3>
```

I valori vengono salvati nella **NVS (Non-Volatile Storage)** dell'ESP32 tramite `Preferences`. Al riavvio successivo, la configurazione verrà caricata automaticamente e il dispositivo entrerà direttamente in modalità **WORKING**, mostrando sul display OLED:

```
WORKING
ID: 1
Gateway: 10
Room: 3
```

---

## Formato del pacchetto LoRa

**Payload** (stringa ASCII):
```
<MAC_ADDRESS> <RSSI_normalizzato>
```

Esempio: `aa:bb:cc:dd:ee:ff 0.743210`

- **MAC**: indirizzo del tag BLE rilevato
- **RSSI normalizzato**: valore float in `[0.0, 1.0]` calcolato su range `[-100, -30] dBm` dopo filtraggio Kalman

Il CRC è un semplice XOR byte-a-byte del payload, usato per il rilevamento di errori lato gateway.

---

## Reset e riconfigurazione

Per cancellare la configurazione salvata e tornare alla modalità CONFIG:

1. premi il **pulsante BTN1** sulla board.
2. Rilascialo: il dispositivo cancellerà le preferenze NVS e si riavvierà.
3. Riapri il monitor seriale e inserisci i nuovi parametri.

---

## Struttura del progetto

```
AncoraOOP/
├── include/
│   ├── BLEScanner.h       # Scanner BLE con filtro Kalman per RSSI
│   ├── ComManager.h       # Classe base astratta (interfaccia Setup/Daemon)
│   ├── DisplayWrapper.h   # Wrapper display OLED
│   └── LoraManager.h      # Gestore LoRa, estende ComManager
├── src/
│   ├── main.cpp           # Entry point: init board, task FreeRTOS
│   ├── BLEScanner.cpp     # Implementazione scan BLE e gestione dispositivi
│   ├── ComManager.cpp     # DaemonWrapper (task FreeRTOS) e lettura seriale
│   ├── DisplayWrapper.cpp # Rendering info su OLED
│   └── LoraManager.cpp    # Macchina a stati CONFIG/WORKING, invio pacchetti
├── lib/                   # Librerie locali (vuota, dipendenze via PlatformIO)
├── test/                  # Test (struttura predisposta)
└── platformio.ini         # Configurazione build PlatformIO
```
