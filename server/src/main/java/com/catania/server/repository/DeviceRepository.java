package com.catania.server.repository;

import java.util.Optional;

import org.springframework.data.jpa.repository.JpaRepository;

import com.catania.server.model.Device;

public interface DeviceRepository extends JpaRepository<Device, String>{

    Optional<Device> findByMac(String mac);
    
}
