package com.catania.server.service;

import java.net.DatagramPacket;
import java.net.DatagramSocket;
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
public class UdpService {

    private final DeviceRepository repository;
    private final DeviceWebSocketHandler wsHandler;
    private final ObjectMapper mapper = new ObjectMapper();

    private static final Pattern MAC_PATTERN = Pattern.compile(
            "^([0-9A-Fa-f]{2}[:-]){5}([0-9A-Fa-f]{2})|([0-9a-fA-F]{4}\\.[0-9a-fA-F]{4}\\.[0-9a-fA-F]{4})$");

    public UdpService(DeviceRepository repository, DeviceWebSocketHandler wsHandler) {
        this.repository = repository;
        this.wsHandler = wsHandler;
    }

    private String ts() {
        return "[" + LocalDateTime.now().format(DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss")) + "]";
    }

    private boolean isValidMACAddress(String str) {
        if (str == null) {
            return false;
        }
        return MAC_PATTERN.matcher(str).matches();
    }

    @PostConstruct
    public void initListener() {
        new Thread(() -> {
            try (DatagramSocket socket = new DatagramSocket(5555)) {
                System.out.println(ts() + " [UDP SERVER] Socket inizializzato. In ascolto su UDP:5555 per la telemetria...");
                byte[] buffer = new byte[1024];

                while (true) {
                    DatagramPacket packet = new DatagramPacket(buffer, buffer.length);
                    socket.receive(packet);

                    String json = new String(packet.getData(), 0, packet.getLength()).trim();
                    System.out.println(ts() + " [UDP INBOUND] Ricevuto payload (" + packet.getLength() + " bytes): " + json);
                    try {
                        Device incoming = mapper.readValue(json, Device.class);

                        if (!isValidMACAddress(incoming.getMac())) {
                            System.out.println(ts() + " [UDP WARN] Payload scartato. Formato MAC Address non conforme: " + incoming.getMac());
                            continue;
                        }

                        // Godot
                        wsHandler.broadcast(incoming);

                        Device toSave = repository.findById(incoming.getMac())
                                .map(existing -> {
                                    int newRoom = incoming.getStanza();
                                    int currentRoom = existing.getStanza();

                                    if (newRoom < 0) {
                                        if (currentRoom == Math.abs(newRoom)) {
                                            existing.setStanza(0);
                                            existing.setLastSeen(System.currentTimeMillis());
                                            System.out.println(ts() + " [DB UPDATE] Smart-Upsert: Dispositivo " + existing.getMac() + " uscito dalla stanza " + Math.abs(newRoom) + ". Nuovo stato: Assente (0)");
                                        } else {
                                            // Ritardo UDP
                                            System.out.println(ts() + " [DB SKIP] Race condition evitata: Dispositivo " + existing.getMac() + " ignora uscita da " + Math.abs(newRoom) + " perche' gia' in stanza " + currentRoom);
                                        }
                                    } else {
                                        existing.setStanza(newRoom);
                                        existing.setLastSeen(System.currentTimeMillis());
                                        System.out.println(ts() + " [DB UPDATE] Smart-Upsert: Dispositivo " + existing.getMac() + " rilevato nella stanza " + newRoom);
                                    }
                                    return existing;
                                })
                                .orElseGet(() -> {
                                    // Nuovo Mac
                                    incoming.setStanza(Math.max(0, incoming.getStanza()));
                                    incoming.setLastSeen(System.currentTimeMillis());
                                    System.out.println(ts() + " [DB INSERT] Nuovo dispositivo censito. MAC: " + incoming.getMac() + ", Stanza assegnata: " + incoming.getStanza());
                                    return incoming;
                                });

                        repository.save(toSave);

                    } catch (Exception e) {
                        System.err.println(ts() + " [UDP ERROR] Deserializzazione fallita. JSON malformato: " + json);
                    }
                }
            } catch (Exception e) {
                System.err.println(ts() + " [UDP FATAL] Errore di binding del socket (Porta 5555 occupata?): " + e.getMessage());
                e.printStackTrace();
            }
        }).start();
    }
}