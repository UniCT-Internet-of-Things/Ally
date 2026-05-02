package com.catania.server.controller;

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

    @PostMapping("/login")
    public ResponseEntity<?> login(@RequestBody Map<String, String> credentials) {
        String password = credentials.get("password");

        if (authService.verifyPassword(password)) {
            System.out.println("[AUTH API] Tentativo di login: ACCESSO CONSENTITO");
            String token = authService.generateToken();
            return ResponseEntity.ok(Map.of("token", token));
        } else {
            System.err.println("[AUTH API] Tentativo di login: ACCESSO NEGATO (Password errata)");
            return ResponseEntity.status(HttpStatus.UNAUTHORIZED)
                                 .body(Map.of("error", "Password errata o non fornita"));
        }
    }
}