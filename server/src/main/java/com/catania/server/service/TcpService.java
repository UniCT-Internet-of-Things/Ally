package com.catania.server.service;

import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.net.ServerSocket;
import java.net.Socket;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.regex.Pattern;

import org.springframework.stereotype.Service;

import com.catania.server.config.DeviceWebSocketHandler;
import com.catania.server.model.Device;
import com.catania.server.repository.DeviceRepository;

import jakarta.annotation.PostConstruct;
import tools.jackson.databind.ObjectMapper;

@Service
public class TcpService {

    private final DeviceRepository repository;
    private final DeviceWebSocketHandler wsHandler;
    private final ObjectMapper mapper = new ObjectMapper();

    private static final Pattern MAC_PATTERN = Pattern.compile(
            "^([0-9A-Fa-f]{2}[:-]){5}([0-9A-Fa-f]{2})|([0-9a-fA-F]{4}\\.[0-9a-fA-F]{4}\\.[0-9a-fA-F]{4})$");

    public TcpService(DeviceRepository repository, DeviceWebSocketHandler wsHandler) {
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

    @PostConstruct
    public void initTcpListener() {
        new Thread(() -> {
            try (ServerSocket serverSocket = new ServerSocket(5555)) {
                System.out.println(ts() + " [TCP SERVER] Socket inizializzato. In ascolto su TCP:5555...");

                while (true) {
                    Socket clientSocket = serverSocket.accept();
                    
                    new Thread(() -> handleClient(clientSocket)).start();
                }
            } catch (Exception e) {
                System.err.println(ts() + " [TCP FATAL] Errore di binding del socket TCP:5555: " + e.getMessage());
                e.printStackTrace();
            }
        }).start();
    }

    private void handleClient(Socket clientSocket) {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(clientSocket.getInputStream()))) {
            
            String json = in.readLine(); 
            
            if (json != null && !json.trim().isEmpty()) {
                json = json.trim();
                System.out.println(ts() + " [TCP INBOUND] Ricevuto payload: " + json);
                
                Device incoming = mapper.readValue(json, Device.class);

                if (!isValidMACAddress(incoming.getMac())) {
                    System.err.println(ts() + " [TCP WARN] Payload scartato. MAC non conforme: " + incoming.getMac());
                    return;
                }

                processTelemetryData(incoming);
            }
        } catch (Exception e) {
            System.err.println(ts() + " [TCP ERROR] Errore di lettura o JSON malformato: " + e.getMessage());
        } finally {
            try {
                clientSocket.close();
            } catch (Exception e) {
                // Ignore close errors
            }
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
                            System.out.println(ts() + " [DB UPDATE] Smart-Upsert: Dispositivo " + existing.getMac() + " uscito. Nuovo stato: Assente (0)");
                        } else {
                            System.out.println(ts() + " [DB SKIP] Race condition evitata per " + existing.getMac());
                        }
                    } else {
                        existing.setStanza(newRoom);
                        existing.setLastSeen(System.currentTimeMillis());
                        System.out.println(ts() + " [DB UPDATE] Smart-Upsert: Dispositivo " + existing.getMac() + " rilevato in stanza " + newRoom);
                    }
                    return existing;
                })
                .orElseGet(() -> {
                    incoming.setStanza(Math.max(0, incoming.getStanza()));
                    incoming.setLastSeen(System.currentTimeMillis());
                    System.out.println(ts() + " [DB INSERT] Nuovo dispositivo censito. MAC: " + incoming.getMac());
                    return incoming;
                });

        repository.save(toSave);
    }
}