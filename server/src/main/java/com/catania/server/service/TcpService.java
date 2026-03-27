package com.catania.server.service;

import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.net.ServerSocket;
import java.net.Socket;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

import org.springframework.stereotype.Service;

import com.catania.server.config.DeviceWebSocketHandler;
import com.catania.server.model.Device;
import com.catania.server.repository.DeviceRepository;

import jakarta.annotation.PostConstruct;
import tools.jackson.databind.ObjectMapper;

/**
 * Servizio di gestione delle comunicazioni inbound tramite protocollo TCP.
 * Implementa la logica di ricezione dati dai Gateway IoT, la validazione dei pacchetti
 * e la persistenza dei dati con logica differenziale per il monitoraggio delle stanze.
 */
@Service
public class TcpService {

    private final DeviceRepository repository;
    private final DeviceWebSocketHandler wsHandler;
    private final ObjectMapper mapper = new ObjectMapper();

    /**
     * Espressione regolare per la validazione di indirizzi MAC in formato standard.
     */
    private static final String MAC_REGEX = "^([0-9A-Fa-f]{2}[:-]){5}([0-9A-Fa-f]{2})|"
                                         + "([0-9a-fA-F]{4}\\.[0-9a-fA-F]{4}\\.[0-9a-fA-F]{4})|"
                                         + "([0-9a-fA-F]{12})$";
    private static final Pattern MAC_PATTERN = Pattern.compile(MAC_REGEX);

    private static final int LISTENING_PORT = 5555;

    public TcpService(DeviceRepository repository, DeviceWebSocketHandler wsHandler) {
        this.repository = repository;
        this.wsHandler = wsHandler;
    }

    private boolean isValidMACAddress(String str) {
        if (str == null) return false;
        Matcher m = MAC_PATTERN.matcher(str);
        return m.matches();
    }

    @PostConstruct
    public void initListener() {
        new Thread(() -> {
            try (ServerSocket serverSocket = new ServerSocket(LISTENING_PORT)) {
                System.out.println("[TCP SERVER] Servizio attivo sulla porta " + LISTENING_PORT);

                while (true) {
                    try (Socket clientSocket = serverSocket.accept();
                         BufferedReader in = new BufferedReader(new InputStreamReader(clientSocket.getInputStream()))) {
                        
                        String clientIp = clientSocket.getInetAddress().getHostAddress();
                        String json = in.readLine();
                        
                        if (json != null && !json.trim().isEmpty()) {
                            processData(json.trim(), clientIp);
                        }
                    } catch (Exception e) {
                        System.err.println("[TCP ERROR] Errore connessione client: " + e.getMessage());
                    }
                }
            } catch (Exception e) {
                System.err.println("[TCP FATAL] Porta " + LISTENING_PORT + " occupata. Avvio fallito.");
            }
        }).start();
    }

    private void processData(String json, String clientIp) {
        try {
            Device incoming = mapper.readValue(json, Device.class);
            String mac = incoming.getMac();

            if (!isValidMACAddress(mac)) {
                System.err.println("[TCP REJECT] Identificativo MAC non valido da " + clientIp + ": " + mac);
                return;
            }

            Device toSave = repository.findById(mac)
                    .map(existing -> {
                        int newRoom = incoming.getStanza();
                        int oldRoom = existing.getStanza();
                        
                        if (newRoom < 0) {
                            if (oldRoom == Math.abs(newRoom)) {
                                System.out.println("[TCP INFO] Evento 'Uscita' rilevato per " + mac + " (Stanza " + oldRoom + ")");
                                existing.setStanza(0);
                            }
                        } else {
                            existing.setStanza(newRoom);
                        }
                        
                        existing.setLastSeen(System.currentTimeMillis());
                        return existing;
                    })
                    .orElseGet(() -> {
                        if (incoming.getStanza() < 0) incoming.setStanza(0);
                        incoming.setLastSeen(System.currentTimeMillis());
                        System.out.println("[TCP NEW] Registrazione nuovo asset: " + mac);
                        return incoming;
                    });

            repository.save(toSave);
            wsHandler.broadcast(toSave);
            
            String status = (toSave.getStanza() == 0) ? "Stato: Assente" : "Aula: " + toSave.getStanza();
            System.out.println("[TCP SUCCESS] Sincronizzazione completata: " + mac + " | " + status);

        } catch (Exception e) {
            System.err.println("[TCP DATA ERROR] Payload malformato ricevuto da " + clientIp);
        }
    }
}