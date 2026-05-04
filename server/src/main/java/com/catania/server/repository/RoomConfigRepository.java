package com.catania.server.repository;

import org.springframework.data.jpa.repository.JpaRepository;

import com.catania.server.model.RoomConfig;

public interface RoomConfigRepository extends JpaRepository<RoomConfig, String> {
}