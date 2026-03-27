/**
 * main.js - Il "cervello" del browser
 * Questo script si collega al server tramite WebSocket (ws://)
 * e ricarica la pagina solo quando arriva un nuovo dato TCP.
 */

document.addEventListener('DOMContentLoaded', function() {
    console.log("Monitoraggio IoT Catania avviato...");

    const timeDisplay = document.getElementById('last-refresh-time');
    if (timeDisplay) {
        timeDisplay.innerText = 'Sync: ' + new Date().toLocaleTimeString();
    }

    // Collegamento al WebSocket gestito dal server Spring Boot
    const socket = new WebSocket('ws://' + window.location.host + '/ws/updates');

    socket.onopen = function() {
        console.log("[WS] Connesso! Il browser ora ascolta i pacchetti TCP...");
    };

    socket.onmessage = function(event) {
        try {
            const data = JSON.parse(event.data);
            console.log("[WS] Nuovo dato ricevuto per il MAC: " + (data.mac || data.MAC));
            
            // Forza il ricaricamento della pagina per mostrare i dati aggiornati dal DB
            window.location.reload();
        } catch (e) {
            console.error("[WS] Errore nel parsing dei dati ricevuti.");
        }
    };

    socket.onclose = function() {
        console.warn("[WS] Connessione chiusa. Riprovo a ricaricare tra 5 secondi...");
        setTimeout(() => window.location.reload(), 5000);
    };

    socket.onerror = function(error) {
        console.error("[WS] Errore di comunicazione WebSocket.");
    };
});