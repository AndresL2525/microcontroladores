#include <Arduino.h>
#include "datos_sensores.h"
#include "sensor_gps.h"
#include "pantalla_tx.h"
#include "espnow_tx.h"

// ============================================================
//  main.cpp  —  TRANSMISOR
//  Sensores: GPS NEO-6M + OLED SSD1306
//  Rol: adquirir GPS, mostrar en pantalla, transmitir por ESP-NOW
//
//  Tiempos de ciclo:
//    - leerGPS()      → cada iteración (no bloqueante)
//    - Pantalla OLED  → cada 1000 ms
//    - Envío ESP-NOW  → cada 500 ms
// ============================================================

// Estructura que se envía al receptor
static DatosSensores paquete;

// Marcas de tiempo para control no bloqueante
static unsigned long tUltimaPantalla = 0;
static unsigned long tUltimoEnvio    = 0;

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println("\n=== TRANSMISOR — HIDROCHALLENGE 2026 ===");

    // Orden: pantalla primero para poder mostrar errores
    iniciarPantallaTX();
    iniciarGPS();
    iniciarEspNowTX();

    // Inicializar estructura (campos del receptor en cero)
    memset(&paquete, 0, sizeof(paquete));

    Serial.println("[MAIN] Setup completo. Iniciando loop...");
}

void loop()
{
    unsigned long ahora = millis();

    // ── 1. Leer GPS en cada ciclo (no bloquea) ──────────────────
    leerGPS();
    obtenerDatosGPS(paquete);

    // ── 2. Actualizar pantalla cada 1000 ms ─────────────────────
    if (ahora - tUltimaPantalla >= 1000UL) {
        tUltimaPantalla = ahora;
        mostrarGPS(paquete);
        mostrarEstadoEnlace(
            getPaquetesEnviados(),
            getUltimoEnvioExitoso()
        );
    }

    // ── 3. Enviar paquete ESP-NOW cada 500 ms ───────────────────
    if (ahora - tUltimoEnvio >= 500UL) {
        tUltimoEnvio = ahora;
        enviarDatos(paquete);

        // Reporte por Serial
        Serial.print("[GPS] Sat:");
        Serial.print(paquete.satelites);
        Serial.print("  Valido:");
        Serial.print(paquete.gpsValido ? "SI" : "NO");
        if (paquete.gpsValido) {
            Serial.print("  Lat:");
            Serial.print(paquete.latitud, 5);
            Serial.print("  Lon:");
            Serial.print(paquete.longitud, 5);
            Serial.print("  Alt:");
            Serial.print(paquete.altitudGPS, 1);
            Serial.print(" m");
        }
        Serial.println();
    }
}
