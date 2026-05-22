package com.catania.server.controller;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.regex.Pattern;

import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.CrossOrigin;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import com.catania.server.config.DeviceWebSocketHandler;
import com.catania.server.model.Device;
import com.catania.server.repository.DeviceRepository;

@RestController
@RequestMapping("/api")
@CrossOrigin(origins = "*")
public class TelemetryController {

    private final DeviceRepository repository;
    private final DeviceWebSocketHandler wsHandler;

    private static final Pattern MAC_PATTERN = Pattern.compile(
            "^([0-9A-Fa-f]{2}[:-]){5}([0-9A-Fa-f]{2})|([0-9a-fA-F]{4}\\.[0-9a-fA-F]{4}\\.[0-9a-fA-F]{4})$");

    public TelemetryController(DeviceRepository repository, DeviceWebSocketHandler wsHandler) {
        this.repository = repository;
        this.wsHandler = wsHandler;
    }

    private String ts() {
        return "[" + LocalDateTime.now().format(DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss")) + "]";
    }

    private boolean isValidMACAddress(String str) {
        if (str == null) return false;
        return MAC_PATTERN.matcher(str).matches();
    }

    @PostMapping("/telemetry")
    public ResponseEntity<String> receiveHttpTelemetry(@RequestBody Device incoming) {
        System.out.println(ts() + " [HTTP INBOUND] Ricevuta telemetria via REST. MAC: " + incoming.getMac());

        if (!isValidMACAddress(incoming.getMac())) {
            System.err.println(ts() + " [HTTP WARN] MAC Address non conforme: " + incoming.getMac());
            return ResponseEntity.status(HttpStatus.BAD_REQUEST).body("MAC non valido");
        }

        try {
            processTelemetryData(incoming);
            return ResponseEntity.ok("Dati processati con successo");
        } catch (Exception e) {
            System.err.println(ts() + " [HTTP ERROR] Errore di processamento: " + e.getMessage());
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body("Errore interno");
        }
    }

    private void processTelemetryData(Device incoming) {
        wsHandler.broadcast(incoming);

        Device toSave = repository.findById(incoming.getMac())
                .map(existing -> {
                    int newRoom = incoming.getStanza();
                    int currentRoom = existing.getStanza();

                    if (newRoom < 0) {
                        if (currentRoom == Math.abs(newRoom)) {
                            existing.setStanza(0);
                            existing.setLastSeen(System.currentTimeMillis());
                            System.out.println(ts() + " [DB UPDATE] Dispositivo " + existing.getMac() + " uscito. Stato: Assente (0)");
                        } else {
                            System.out.println(ts() + " [DB SKIP] Race condition evitata per " + existing.getMac());
                        }
                    } else {
                        existing.setStanza(newRoom);
                        existing.setLastSeen(System.currentTimeMillis());
                        System.out.println(ts() + " [DB UPDATE] Dispositivo " + existing.getMac() + " rilevato in stanza " + newRoom);
                    }
                    return existing;
                })
                .orElseGet(() -> {
                    incoming.setStanza(Math.max(0, incoming.getStanza()));
                    incoming.setLastSeen(System.currentTimeMillis());
                    System.out.println(ts() + " [DB INSERT] Nuovo dispositivo registrato: " + incoming.getMac());
                    return incoming;
                });

        repository.save(toSave);
    }
}