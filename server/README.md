
# Real-Time Synchronization between ESP32 Hardware and 3D Digital Twin

This server is the central orchestrator of a hybrid indoor tracking system merging active radio signals (RSSI) to monitor assets and personnel within a university department.



## Features

- TCP Data Inbound (Port 5555): Reliable reception of JSON frames from IoT Gateways via TCP sockets, replacing legacy UDP for guaranteed data integrity.
- Smart Persistence (Upsert): MariaDB uses the MAC Address as the Primary Key, automatically updating existing sensor records to prevent duplicates.
- Differential Logic: Intelligent "room exit" management using negative indices (e.g., -393 to signal that a device has left Room 393).
- Real-Time WebSockets: Instant synchronization between the server and the web dashboard. Updates occur without page refreshes.
- REST API for Digital Twin: Dedicated endpoints for Godot Engine integration (WASM/HTML5 export).
- Modern UI: Clean dashboard featuring filtered search, online/offline status detection, and dynamic visualization.



## System Architecture
#### Three-layer model:
    1. Edge Layer (Hardware): ESP32 boards scan the radio environment and transmit JSON via TCP.
    2. Orchestration Layer (Spring Boot): Processes incoming signals, stabilizes data via logic filters, and manages database persistence.
    3. Visualization Layer (Frontend): HTML5/Vanilla JS Dashboard and Godot 3D Map synchronized via WebSocket.
## Technical Requirements

- OS: Fedora Linux (Recommended) or any Unix-like environment.

- Java: Version 25 (LTS).

- Framework: Spring Boot 4.0.3.

- Database: MariaDB / MySQL.

- Build Tool: Maven.
## Setup and Installation

### 1. Database Preparation

```
CREATE DATABASE YOUR_DATABASE_NAME;

CREATE USER 'YOUR_NAME'@'localhost' IDENTIFIED BY 'YOUR_PASSWORD';

GRANT ALL PRIVILEGES ON YOUR_DATABASE_NAME.* TO 'YOUR_NAME'@'localhost';

FLUSH PRIVILEGES;
```


### 2. Configuration
Ensure your src/main/resources/application.properties file reflects your database credentials:

```
spring.datasource.url=jdbc:mariadb://localhost:3306/YOUR_DATABASE_NAME

spring.datasource.username=YOUR_NAME

spring.datasource.password=YOUR_PASSWORD
```

### 3. Start the Server
Navigate to the project root and run:

```
./mvnw clean spring-boot:run
```

### 4. Testing
To simulate a hardware device sending data, run this command from your terminal:
```
echo '{"MAC":"AA:BB:CC:DD:EE:FF", "stanza":393}' | nc localhost 5555
```


## API & WebSocket Endpoints


| Service | Protocol     | URL                |
| :-------- | :------- | :------------------------- |
| `Web Dashboard` | `HTTP` | `http://localhost:8080/home` |
| `JSON API (All)` | `REST` | `http://localhost:8080/api/devices` |
| `JSON API (Single)` | `REST` | `http://localhost:8080/api/devices/{MAC}` |
| `Real-time Stream` | `WebSocket` | `ws://localhost:8080/ws/updates` |



## Security & Integrity

- Anti-SQL Injection: Handled natively via Spring Data JPA Prepared Statements.

- XSS Protection: Automatic HTML escaping provided by Thymeleaf templates.

- CORS Policy: Enabled (@CrossOrigin) to allow seamless integration with Godot WebAssembly.

- Data Integrity: Unique MAC address constraints prevent database pollution.

- MAC Validation: Integrated Regex filter in the TCP service to discard malformed or corrupted hardware packets.
## Authors

- [@Gamessmile](https://www.github.com/Gamessmile)

    ##### _Project developed for the IoT Course - Catania 2026_