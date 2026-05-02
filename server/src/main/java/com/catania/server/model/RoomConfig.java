package com.catania.server.model;

import java.util.Map;

import jakarta.persistence.Entity;
import jakarta.persistence.Id;

@Entity
public class RoomConfig {

    @Id
    private String etichetta; 
    
    private String level;
    
    private float positionX;
    private float positionY;
    private float positionZ;
    
    private float scaleX;
    private float scaleZ;

    public RoomConfig() {}

    public RoomConfig(Map<String, Object> data) {
        this.etichetta = (String) data.get("etichetta");
        this.level = (String) data.get("level");
        this.positionX = ((Number) data.get("positionX")).floatValue();
        this.positionY = ((Number) data.get("positionY")).floatValue();
        this.positionZ = ((Number) data.get("positionZ")).floatValue();
        this.scaleX = ((Number) data.get("scaleX")).floatValue();
        this.scaleZ = ((Number) data.get("scaleZ")).floatValue();
    }

    public String getEtichetta() { return etichetta; }
    public void setEtichetta(String etichetta) { this.etichetta = etichetta; }

    public String getLevel() { return level; }
    public void setLevel(String level) { this.level = level; }

    public float getPositionX() { return positionX; }
    public void setPositionX(float positionX) { this.positionX = positionX; }

    public float getPositionY() { return positionY; }
    public void setPositionY(float positionY) { this.positionY = positionY; }

    public float getPositionZ() { return positionZ; }
    public void setPositionZ(float positionZ) { this.positionZ = positionZ; }

    public float getScaleX() { return scaleX; }
    public void setScaleX(float scaleX) { this.scaleX = scaleX; }

    public float getScaleZ() { return scaleZ; }
    public void setScaleZ(float scaleZ) { this.scaleZ = scaleZ; }
}