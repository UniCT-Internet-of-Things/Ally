/**
 * main.js - Il "cervello" del browser
 * Questo script si collega al server tramite WebSocket (ws://)
 * e ricarica la pagina solo quando arriva un nuovo dato UDP.
 */

document.addEventListener('DOMContentLoaded', function() {
    console.log("Monitoraggio IoT Catania avviato...");

    const timeDisplay = document.getElementById('last-refresh-time');
    if (timeDisplay) {
        timeDisplay.innerText = 'Ultimo segnale: ' + new Date().toLocaleTimeString();
    }


    const socket = new WebSocket('ws://' + window.location.host + '/ws/updates');

    socket.onopen = function() {
        console.log("[WS] Connesso! Il browser ora ascolta i pacchetti UDP...");
    };

    socket.onmessage = function(event) {
        const data = JSON.parse(event.data);
        console.log("[WS] Nuovo dato ricevuto per il MAC: " + data.MAC);
        

        window.location.reload();
    };

    socket.onclose = function() {
        console.warn("[WS] Connessione chiusa. Riprovo a ricaricare tra 5 secondi...");
        setTimeout(() => window.location.reload(), 5000);
    };

    socket.onerror = function(error) {
        console.error("[WS] Errore di comunicazione WebSocket.");
    };
});