/**
 * main.js - Il "cervello" del browser
 * Questo script si collega al server tramite WebSocket (ws://)
 * e ricarica la pagina solo quando arriva un nuovo dato TCP.
 */

document.addEventListener('DOMContentLoaded', function() {
    console.log("Ally Dashboard avviata correttamente...");

    const timeDisplay = document.getElementById('last-refresh-time');
    if (timeDisplay) {
        timeDisplay.innerText = 'Sync: ' + new Date().toLocaleTimeString();
    }

    const wsProtocol = window.location.protocol === 'https:' ? 'wss://' : 'ws://';
    const socket = new WebSocket(wsProtocol + window.location.host + '/ws/dashboard');

    socket.onopen = function() {
        console.log("[WS] Connesso! Ally è in ascolto di pacchetti UDP sulla porta 5555...");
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