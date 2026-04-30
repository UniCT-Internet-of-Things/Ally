package com.catania.server.config;

import java.util.List;
import java.util.Set;
import java.util.concurrent.CopyOnWriteArraySet;

import org.springframework.stereotype.Component;
import org.springframework.web.socket.CloseStatus;
import org.springframework.web.socket.TextMessage;
import org.springframework.web.socket.WebSocketSession;
import org.springframework.web.socket.handler.TextWebSocketHandler;

import com.catania.server.model.Device;
import com.catania.server.repository.DeviceRepository;

import tools.jackson.databind.ObjectMapper;

@Component
public class DeviceWebSocketHandler extends TextWebSocketHandler {

    private final Set<WebSocketSession> sessions = new CopyOnWriteArraySet<>();
    private final ObjectMapper mapper = new ObjectMapper();
    private final DeviceRepository repository;

    public DeviceWebSocketHandler(DeviceRepository repository) {
        this.repository = repository;
    }

    @Override
    public void afterConnectionEstablished(WebSocketSession session) {
        sessions.add(session);

        String path = session.getUri().getPath();

        if (path != null && path.contains("/ws/updates")) {
            // GODOT:
            try {
                List<Device> devices = repository.findAll();
                System.out.println("[WS] Invio storia a Godot (" + devices.size() + " disp.)");
                for (Device d : devices) {
                    String json = mapper.writeValueAsString(d);
                    session.sendMessage(new TextMessage(json));
                }
            } catch (Exception e) {
                System.err.println("[WS ERROR] Errore invio iniziale: " + e.getMessage());
            }
        } else {
            // DASHBOARD:
            System.out.println("[WS] Dashboard collegata su /ws/dashboard (silenziosa)");
        }
    }

    @Override
    public void afterConnectionClosed(WebSocketSession session, CloseStatus status) {
        sessions.remove(session);
        System.out.println("[WS] Client scollegato.");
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
            System.err.println("[WS ERROR] Errore broadcast: " + e.getMessage());
        }
    }
}