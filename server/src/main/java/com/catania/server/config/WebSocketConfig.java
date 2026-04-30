package com.catania.server.config;

import org.springframework.context.annotation.Configuration;
import org.springframework.web.socket.config.annotation.EnableWebSocket;
import org.springframework.web.socket.config.annotation.WebSocketConfigurer;
import org.springframework.web.socket.config.annotation.WebSocketHandlerRegistry;

@Configuration
@EnableWebSocket
public class WebSocketConfig implements WebSocketConfigurer {

    private final DeviceWebSocketHandler handler;

    public WebSocketConfig(DeviceWebSocketHandler handler) {
        this.handler = handler;
    }

    @Override
    public void registerWebSocketHandlers(WebSocketHandlerRegistry registry) {
        // Entrambi usano lo stesso handler, ma percorsi diversi
        registry.addHandler(handler, "/ws/updates").setAllowedOrigins("*"); // Godot
        registry.addHandler(handler, "/ws/dashboard").setAllowedOrigins("*"); // Dashboard
    }

}