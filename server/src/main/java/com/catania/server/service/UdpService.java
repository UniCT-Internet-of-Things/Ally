package com.catania.server.service;

import java.net.DatagramPacket;
import java.net.DatagramSocket;
import java.util.regex.*;

import org.springframework.stereotype.Service;

import com.catania.server.config.DeviceWebSocketHandler;
import com.catania.server.model.Device;
import com.catania.server.repository.DeviceRepository;

import jakarta.annotation.PostConstruct;
import tools.jackson.databind.ObjectMapper;

/**
 * Servizio core per la ricezione dati hardware.
 * Ascolta sulla porta 5555, salva su database MariaDB 
 * e notifica i client connessi via WebSocket.
 */

@Service
public class UdpService {

    private final DeviceRepository repository;
    private final DeviceWebSocketHandler wsHandler;
    private final ObjectMapper mapper = new ObjectMapper();

    public UdpService(DeviceRepository repository, DeviceWebSocketHandler wsHandler) {
        this.repository = repository;
        this.wsHandler = wsHandler;
    }
    private boolean isValidMACAddress(String str){
        String regex = "^([0-9A-Fa-f]{2}[:-])"
                       + "{5}([0-9A-Fa-f]{2})|"
                       + "([0-9a-fA-F]{4}\\."
                       + "[0-9a-fA-F]{4}\\."
                       + "[0-9a-fA-F]{4})$";
        Pattern p = Pattern.compile(regex);
        if (str == null)
        {
            return false;
        }
        Matcher m = p.matcher(str);
        return m.matches();
    }
    @PostConstruct
    public void initListener() {
        // Avviamo il thread di ascolto per non bloccare l'avvio del server web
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
                        
                        
                        Device toSave = repository.findById(incoming.getMac())
                                .map(existing -> {
                                    existing.setStanza(incoming.getStanza());
                                    existing.setLastSeen(System.currentTimeMillis());
                                    System.out.println("[UPDATE] MAC esistente aggiornato: " + existing.getMac());
                                    return existing;
                                })
                                .orElseGet(() -> {
                                    incoming.setLastSeen(System.currentTimeMillis());
                                    System.out.println("[INSERT] Registrato nuovo MAC: " + incoming.getMac());
                                    return incoming;
                                });
                        if(isValidMACAddress(toSave.getMac())){
                            // Salvataggio su MariaDB
                            if(toSave.getStanza() > 0){
                                repository.save(toSave);
                            }
                            // BROADCAST REAL-TIME: Inviamo il dato al WebSocket per la dashboard
                            wsHandler.broadcast(toSave);
                        }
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