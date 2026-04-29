package com.catania.server.controller;

import java.util.List;

import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.CrossOrigin;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import com.catania.server.model.Device;
import com.catania.server.repository.DeviceRepository;

@RestController
@RequestMapping("/api/devices")
@CrossOrigin(origins = "*")
public class DeviceRestController {

    private final DeviceRepository repository;

    public DeviceRestController(DeviceRepository repository) {
        this.repository = repository;
    }

    @GetMapping
    public List<Device> getAll() {
        return repository.findAll();
    }

    @GetMapping("/{mac}")
    public ResponseEntity<Device> getByMac(@PathVariable String mac) {
        return repository.findById(mac)
                .map(ResponseEntity::ok)
                .orElse(ResponseEntity.notFound().build());
    }
}