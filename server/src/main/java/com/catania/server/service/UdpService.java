package com.catania.server.service;

import java.net.DatagramPacket;
import java.net.DatagramSocket;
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
        "^([0-9A-Fa-f]{2}[:-]){5}([0-9A-Fa-f]{2})|([0-9a-fA-F]{4}\\.[0-9a-fA-F]{4}\\.[0-9a-fA-F]{4})$"
    );

    public UdpService(DeviceRepository repository, DeviceWebSocketHandler wsHandler) {
        this.repository = repository;
        this.wsHandler = wsHandler;
    }

    private boolean isValidMACAddress(String str){
        if (str == null) {
            return false;
        }
        return MAC_PATTERN.matcher(str).matches();
    }

    @PostConstruct
    public void initListener() {
        new Thread(() -> {
            try (DatagramSocket socket = new DatagramSocket(5555)) {
                System.out.println("[UDP SERVER] In ascolto sulla porta 5555... Pronto!");
                byte[] buffer = new byte[1024];

                while (true) {
                    DatagramPacket packet = new DatagramPacket(buffer, buffer.length);
                    socket.receive(packet);
                    
                    String json = new String(packet.getData(), 0, packet.getLength()).trim();
                    System.out.println("[UDP] Pacchetto ricevuto: " + json);
                    
                    try {
                        Device incoming = mapper.readValue(json, Device.class);
                        
                        if (!isValidMACAddress(incoming.getMac())) {
                            System.out.println("[UDP SKIP] MAC non valido ignorato: " + incoming.getMac());
                            continue; 
                        }

                        //Godot
                        wsHandler.broadcast(incoming);
                        
                        Device toSave = repository.findById(incoming.getMac())
                                .map(existing -> {
                                    int newRoom = incoming.getStanza();
                                    int currentRoom = existing.getStanza();

                                    if (newRoom < 0) {
                                        if (currentRoom == Math.abs(newRoom)) {
                                            existing.setStanza(0);
                                            existing.setLastSeen(System.currentTimeMillis());
                                            System.out.println("[UPDATE] MAC: [" + existing.getMac() + "] uscito dalla stanza: [" + Math.abs(newRoom) + "], impostato Assente (0)");
                                        } else {
                                            // Ritardo UDP
                                            System.out.println("[UDP SKIP] Uscita da [" + Math.abs(newRoom) + "] ignorata. Il MAC: [" + existing.getMac() + "] è già in stanza: [" + currentRoom + "]");
                                        }
                                    } else {
                                        existing.setStanza(newRoom);
                                        existing.setLastSeen(System.currentTimeMillis());
                                        System.out.println("[UPDATE] MAC: [" + existing.getMac() + "] spostato in stanza: [" + newRoom + "]");
                                    }
                                    return existing;
                                })
                                .orElseGet(() -> {
                                    // Nuovo Mac
                                    incoming.setStanza(Math.max(0, incoming.getStanza()));
                                    incoming.setLastSeen(System.currentTimeMillis());
                                    System.out.println("[INSERT] Registrato nuovo MAC: [" + incoming.getMac() + "] in stanza: [" + incoming.getStanza() + "]");
                                    return incoming;
                                });

                        repository.save(toSave);

                    } catch (Exception e) {
                        System.err.println("[UDP ERROR] Formato JSON non valido: " + json);
                    }
                }
            } catch (Exception e) {
                System.err.println("[UDP CRITICAL] Impossibile avviare il socket UDP: " + e.getMessage());
                e.printStackTrace();
            }
        }).start();
    }
}