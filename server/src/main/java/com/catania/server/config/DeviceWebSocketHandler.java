package com.catania.server.config;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.concurrent.CopyOnWriteArraySet;

import org.springframework.stereotype.Component;
import org.springframework.web.socket.CloseStatus;
import org.springframework.web.socket.TextMessage;
import org.springframework.web.socket.WebSocketSession;
import org.springframework.web.socket.handler.TextWebSocketHandler;

import com.catania.server.model.Device;
import com.catania.server.model.RoomConfig;
import com.catania.server.repository.DeviceRepository;
import com.catania.server.repository.RoomConfigRepository;
import com.catania.server.service.AuthService;

import tools.jackson.databind.ObjectMapper;

@Component
public class DeviceWebSocketHandler extends TextWebSocketHandler {

    private final Set<WebSocketSession> sessions = new CopyOnWriteArraySet<>();
    private final Set<WebSocketSession> adminSessions = new CopyOnWriteArraySet<>();

    private final ObjectMapper mapper = new ObjectMapper();
    private final DeviceRepository repository;
    private final RoomConfigRepository roomRepository;
    private final AuthService authService;

    public DeviceWebSocketHandler(DeviceRepository repository, AuthService authService, RoomConfigRepository roomRepository) {
        this.repository = repository;
        this.authService = authService;
        this.roomRepository = roomRepository;
    }

    private String ts() {
        return "[" + LocalDateTime.now().format(DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss")) + "]";
    }

    @Override
    public void afterConnectionEstablished(WebSocketSession session) {
        sessions.add(session);
        String path = session.getUri().getPath();

        if (path != null && path.contains("/ws/updates")) {
            try {
                // 1. Invio Storia Dispositivi
                List<Device> devices = repository.findAll();
                System.out.println(ts() + " [WSS SYNC] Handshake completato. Invio storico di " + devices.size() + " dispositivi al client Palantir.");
                for (Device d : devices) {
                    session.sendMessage(new TextMessage(mapper.writeValueAsString(d)));
                }

                // 2. Invio Storia Stanze
                List<RoomConfig> rooms = roomRepository.findAll();
                System.out.println(ts() + " [WSS SYNC] Invio layout strutturale: " + rooms.size() + " stanze sincronizzate.");
                for (RoomConfig r : rooms) {
                    String json = mapper.writeValueAsString(Map.of("action", "room_update", "data", r));
                    session.sendMessage(new TextMessage(json));
                }
            } catch (Exception e) {
                System.err.println(ts() + " [WSS ERROR] Fallimento nel Full State Sync iniziale: " + e.getMessage());
            }
        } else {
            System.out.println(ts() + " [WSS CONN] Nuovo client Web Dashboard connesso su /ws/dashboard (Modalita' silenziosa)");
        }
    }

    @Override
    protected void handleTextMessage(WebSocketSession session, TextMessage message) throws Exception {
        String payload = message.getPayload();
        try {
            @SuppressWarnings("unchecked")
            Map<String, Object> data = mapper.readValue(payload, Map.class);
            String action = (String) data.get("action");

            if ("authenticate".equals(action)) {
                String token = (String) data.get("token");
                if (token != null && authService.validateToken(token)) {
                    adminSessions.add(session);
                    System.out.println(ts() + " [WSS GATEKEEPER] Privilege Elevation completata: Sessione " + session.getId() + " promossa a ruolo ADMIN.");
                    session.sendMessage(new TextMessage("{\"status\": \"admin_granted\"}"));
                } else {
                    System.out.println(ts() + " [WSS GATEKEEPER] Validazione JWT fallita per la sessione " + session.getId() + ". Ruolo assegnato: GUEST.");
                    session.sendMessage(new TextMessage("{\"status\": \"guest\"}"));
                }
                return;
            }

            if ("move_room".equals(action)) {
                if (adminSessions.contains(session)) {
                    @SuppressWarnings("unchecked")
                    Map<String, Object> roomData = (Map<String, Object>) data.get("data");
                    
                    if (roomData != null) {
                        RoomConfig config = new RoomConfig(roomData);
                        roomRepository.save(config);
                        
                        System.out.println(ts() + " [WSS ADMIN] Modifica layout autorizzata. Stanza '" + config.getEtichetta() + "' salvata con successo nel DB.");                        
                        // Sync online client
                        broadcast(Map.of("action", "room_update", "data", config));
                    }
                } else {
                    System.err.println(ts() + " [WSS SECURITY] Pacchetto 'move_room' scartato. La sessione " + session.getId() + " non possiede i privilegi di ADMIN.");
                }
            }
        } catch (Exception e) {
            System.err.println(ts() + " [WSS WARN] Payload in ingresso non valido o azione sconosciuta. Ignorato. Causa: " + e.getMessage());
        }
    }

    @Override
    public void afterConnectionClosed(WebSocketSession session, CloseStatus status) {
        sessions.remove(session);
        adminSessions.remove(session);
        System.out.println(ts() + " [WSS CONN] Connessione chiusa. Sessione: " + session.getId() + " disconnessa.");
    }

    public void broadcast(Object data) {
        try {
            String json = mapper.writeValueAsString(data);
            for (WebSocketSession s : sessions) {
                if (s.isOpen()) {
                    s.sendMessage(new TextMessage(json));
                }
            }
        } catch (Exception e) {
            System.err.println(ts() + " [WSS ERROR] Fallimento durante il broadcast ai client: " + e.getMessage());
        }
    }
}