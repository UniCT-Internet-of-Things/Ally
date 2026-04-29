# 📡 Ally — Sistema IoT di Localizzazione Indoor del Personale


Ally è un sistema IoT per la **localizzazione indoor del personale** in ambienti aziendali, industriali o sanitari. Attraverso piccoli tag indossabili e un'architettura distribuita a tre livelli, Ally permette di tracciare in tempo reale la posizione delle persone all'interno di un edificio — in modo discreto, efficiente e scalabile.

---

## Scenari d'uso

| Scenario | Descrizione |
|---|---|
| **Safety** | Localizzazione rapida del personale in caso di emergenza (incendio, evacuazione) |
| **Space Analytics** | Analisi dell'utilizzo degli spazi per ottimizzarne la disposizione |
| **Accesso e Presenza** | Monitoraggio automatico della presenza in aree riservate |

---

## Architettura

Il sistema è composto da **quattro elementi fondamentali**:

```
Tag  ──(BLE Advertising)──▶  Ancora  ──(LoRa)──▶  Gateway  ──(UDP/JSON)──▶  Server
                              Filtro Kalman          Edge AI                  DB + 3D
```

| Componente | Funzione |
|---|---|
| **Tag** | Chip indossabile dal dipendente; trasmette periodicamente segnali BLE alle Ancore vicine |
| **Ancora** | Riceve i segnali BLE, applica il Filtro di Kalman e li invia al Gateway via LoRa |
| **Gateway** | Classifica la presenza/assenza del Tag tramite Edge AI e invia i dati al Server via UDP |
| **Server** | Mantiene il database delle posizioni e genera la visualizzazione 3D in tempo reale |

### Architettura a Tre Layer

```
┌─────────────────────────────────────────────┐
│  Application Layer  │  Server + DB + 3D      │
├─────────────────────────────────────────────┤
│  Edge Layer         │  Ancore + Gateway      │
│                     │  Filtro Kalman + AI    │
├─────────────────────────────────────────────┤
│  Perception Layer   │  Tag BLE               │
└─────────────────────────────────────────────┘
```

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

### UDP (Gateway → Server)
- Bassa latenza rispetto a TCP
- La perdita occasionale di un pacchetto è accettabile in favore della velocità complessiva

---

## Algoritmi e Intelligenza Artificiale

### Filtro di Kalman (Ancore)
Stabilizza le letture RSSI tramite un algoritmo ricorsivo che:
1. **Predice** la posizione logica del segnale
2. **Corregge** iterativamente l'errore di stima
3. Restituisce una distanza stabile anche in presenza di forti fluttuazioni ambientali

### TinyML + Knowledge Distillation (Gateway)
Il modello di localizzazione gira direttamente sul Gateway tramite **TensorFlow Lite for Microcontrollers**.

```
Teacher Model (grande, offline)
        │
        │  Knowledge Distillation
        ▼
Student Model (leggero, on-device)
        │
        │  Binary Classification
        ▼
  Tag dentro/fuori stanza?
```

**Pipeline del modello Student:**
- **Input:** vettore RSSI dalle 4 Ancore della stanza
- **Elaborazione:** analisi della distribuzione della potenza del segnale
- **Output:** decisione binaria — il Tag si trova *dentro* o *fuori* dalla stanza

---

## Backend

### Stack Tecnologico
- **Framework:** Java Spring Boot
- **ORM:** Spring Data JPA
- **Database:** MariaDB

### Pattern Upsert
```
Ricezione MAC address
        │
        ├── Tag già presente? → Aggiorna posizione + timestamp
        └── Tag nuovo?        → Crea nuovo record
```

---

## Interfaccia Grafica

### Visualizzazione 3D (Godot + Blender)
- Scene e modelli realizzati in **Blender** con add-on *Archmesh*
- Comunicazione Server ↔ Godot tramite **WebSocket**
- Aggiornamento in tempo reale della posizione dei Tag sulla mappa 3D
- Ogni stanza è un oggetto indipendente con la propria rappresentazione grafica

### Web Dashboard
- Accessibile via browser, senza dipendenze da Godot
- Tabella con indirizzi MAC e posizioni correnti
- Aggiornamento automatico tramite sistema **event-driven basato su WebSocket**
- Nessun refresh manuale necessario

---

## Punti di Forza

-  **Semplicità architetturale** — ogni componente ha un ruolo ben definito
-  **Efficienza energetica** — BLE advertising e LoRa minimizzano il consumo nei nodi periferici
-  **Intelligenza distribuita** — il modello AI gira sul Gateway, riducendo latenza e traffico verso il Server
-  **Doppia interfaccia** — dashboard 3D immersiva + web dashboard testuale

---

## Team

- Lorenzo Calogero Amico
- Marco Cunsolo
- Emiliano Di Fazio
- Kim Joy Randazzo
- Santo Alessandro Sciacca

