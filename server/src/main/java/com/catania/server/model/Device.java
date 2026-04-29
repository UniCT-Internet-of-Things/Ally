package com.catania.server.model;

import com.fasterxml.jackson.annotation.JsonProperty;

import jakarta.persistence.Entity;
import jakarta.persistence.Id;;

@Entity
public class Device {

    @Id
    @JsonProperty("MAC")
    private String mac; //(PK)
    
    private int stanza;
    private long lastSeen;

    
    public Device() {}

    public Device(String mac, int stanza) {
        this.mac = mac;
        this.stanza = stanza;
        this.lastSeen = System.currentTimeMillis();
    }

    // Getter e Setter
    public String getMac() { return mac; }
    public void setMac(String mac) { this.mac = mac; }

    public int getStanza() { return stanza; }
    public void setStanza(int stanza) { this.stanza = stanza; }

    public long getLastSeen() { return lastSeen; }
    public void setLastSeen(long lastSeen) { this.lastSeen = lastSeen; }
}