package com.catania.server;

import org.springframework.boot.SpringApplication;
import org.springframework.boot.autoconfigure.SpringBootApplication;
import org.springframework.boot.context.event.ApplicationReadyEvent;
import org.springframework.context.event.EventListener;

@SpringBootApplication
public class ServerApplication {

    public static void main(String[] args) {
        SpringApplication.run(ServerApplication.class, args);
    }

    @EventListener(ApplicationReadyEvent.class)
    public void doSomethingAfterStartup() {
        System.out.println("\n");
        System.out.println("======================================================");
        System.out.println(" 🚀 SERVER ALLY PRONTO E OPERATIVO! 🚀");
        System.out.println("======================================================");
        System.out.println(" 🌐 Clicca qui per la Dashboard: http://localhost:8080/home");
        System.out.println(" ⚙️  API Dati: http://localhost:8080/api/devices");
        System.out.println("======================================================\n");
		System.out.println("Premi CTRL+C per fermare il server.\n");
    }

}