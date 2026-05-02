package com.catania.server.controller;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.Map;

import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.CrossOrigin;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import com.catania.server.service.AuthService;

@RestController
@RequestMapping("/api")
@CrossOrigin(origins = "*")
public class AuthController {

    private final AuthService authService;

    public AuthController(AuthService authService) {
        this.authService = authService;
    }

    private String ts() {
        return "[" + LocalDateTime.now().format(DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss")) + "]";
    }

    @PostMapping("/login")
    public ResponseEntity<?> login(@RequestBody Map<String, String> credentials) {
        String password = credentials.get("password");

        if (authService.verifyPassword(password)) {
            System.out.println(ts() + " [REST API] Autenticazione /api/login: ACCESSO CONSENTITO. Token JWT generato.");
            String token = authService.generateToken();
            return ResponseEntity.ok(Map.of("token", token));
        } else {
            System.err.println(ts() + " [REST API] Autenticazione /api/login: ACCESSO NEGATO. Credenziali fornite non valide.");
            return ResponseEntity.status(HttpStatus.UNAUTHORIZED)
                                 .body(Map.of("error", "Password errata o non fornita"));
        }
    }
}