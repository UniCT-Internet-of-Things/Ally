package com.catania.server.service;

import java.security.Key;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.Date;

import org.springframework.beans.factory.annotation.Value;
import org.springframework.stereotype.Service;

import io.jsonwebtoken.Jwts;
import io.jsonwebtoken.SignatureAlgorithm;
import io.jsonwebtoken.security.Keys;

@Service
public class AuthService {

    @Value("${ally.admin.password}")
    private String adminPassword;

    private final Key secretKey = Keys.secretKeyFor(SignatureAlgorithm.HS256);

    private String ts() {
        return "[" + LocalDateTime.now().format(DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss")) + "]";
    }

    public boolean verifyPassword(String password) {
        if (password == null || password.trim().isEmpty()) {
            return false;
        }
        return adminPassword.equals(password);
    }

    // Token valido per 2h
    public String generateToken() {
        return Jwts.builder()
                .setSubject("PalantirAdmin")
                .setIssuedAt(new Date())
                .setExpiration(new Date(System.currentTimeMillis() + 7200000)) // +2 ore
                .signWith(secretKey)
                .compact();
    }

    public boolean validateToken(String token) {
        try {
            Jwts.parserBuilder().setSigningKey(secretKey).build().parseClaimsJws(token);
            return true;
        } catch (Exception e) {
            System.err.println(ts() + " [AUTH ERROR] Validazione JWT fallita. Token manomesso o scaduto.");
            return false;
        }
    }
}