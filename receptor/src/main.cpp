#include <Arduino.h>
#include <Wire.h>
#include "datos_sensores.h"
#include "sensor_bmp280.h"
#include "sensor_mpu6050.h"
#include "pantalla_rx.h"
#include "espnow_rx.h"

// ============================================================
//  main.cpp  —  RECEPTOR (estación terrena)
//  Sensores locales: BMP280 + MPU6050 + OLED SSD1306
//  Datos remotos:    GPS (recibido del transmisor vía ESP-NOW)
//
//  Tiempos de ciclo:
//    - hayNuevoPaquete()  → cada iteración (no bloqueante)
//    - leerBMP280/MPU6050 → cada 500 ms
//    - Pantalla OLED      → cada 3 s (gestionado internamente)
//    - Reporte Serial     → cada 500 ms
// ============================================================

static DatosSensores datos;  // Estado completo del sistema

static unsigned long tUltimaSensores = 0;

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println("\n=== RECEPTOR — HIDROCHALLENGE 2026 ===");

    // I2C compartido entre BMP280, MPU6050 y OLED
    Wire.begin(21, 22);

    // Pantalla primero: permite mostrar errores de sensores
    iniciarPantallaRX();

    if (!iniciarBMP280()) {
        // Error no fatal: seguir sin BMP280 para no bloquear la recepción GPS
        Serial.println("[MAIN] Continuando sin BMP280.");
    }

    if (!iniciarMPU6050()) {
        Serial.println("[MAIN] Continuando sin MPU6050.");
    }

    // ESP-NOW al final: imprime la MAC para configurar el transmisor
    iniciarEspNowRX();

    memset(&datos, 0, sizeof(datos));
    Serial.println("[MAIN] Setup completo. Iniciando loop...\n");
}

void loop()
{
    unsigned long ahora = millis();

    // ── 1. Procesar paquete GPS recibido (si hay uno nuevo) ─────
    DatosSensores paqueteRemoto;
    if (hayNuevoPaquete(paqueteRemoto)) {
        // Actualizar solo los campos GPS en la estructura principal
        datos.latitud    = paqueteRemoto.latitud;
        datos.longitud   = paqueteRemoto.longitud;
        datos.altitudGPS = paqueteRemoto.altitudGPS;
        datos.satelites  = paqueteRemoto.satelites;
        datos.gpsValido  = paqueteRemoto.gpsValido;

        Serial.print("[RX #");
        Serial.print(getPaquetesRecibidos());
        Serial.print("] GPS — Sat:");
        Serial.print(datos.satelites);
        Serial.print("  Valido:");
        Serial.print(datos.gpsValido ? "SI" : "NO");
        if (datos.gpsValido) {
            Serial.print("  Lat:");
            Serial.print(datos.latitud, 5);
            Serial.print("  Lon:");
            Serial.print(datos.longitud, 5);
            Serial.print("  AltGPS:");
            Serial.print(datos.altitudGPS, 1);
            Serial.print(" m");
        }
        Serial.println();
    }

    // ── 2. Leer sensores locales cada 500 ms ────────────────────
    if (ahora - tUltimaSensores >= 500UL) {
        tUltimaSensores = ahora;

        leerBMP280(datos);
        leerMPU6050(datos);

        // Reporte completo por Serial
        Serial.println("----------- SENSORES LOCALES -----------");
        Serial.print("[BMP280] Temp:");
        Serial.print(datos.temperatura, 1);
        Serial.print(" C  Pres:");
        Serial.print(datos.presion, 1);
        Serial.print(" hPa  AltBaro:");
        Serial.print(datos.altitudBaro, 1);
        Serial.println(" m");

        Serial.print("[MPU6050] Ax:");
        Serial.print(datos.accelX, 2);
        Serial.print(" Ay:");
        Serial.print(datos.accelY, 2);
        Serial.print(" Az:");
        Serial.print(datos.accelZ, 2);
        Serial.print(" m/s²  |  Gx:");
        Serial.print(datos.giroX, 3);
        Serial.print(" Gy:");
        Serial.print(datos.giroY, 3);
        Serial.print(" Gz:");
        Serial.print(datos.giroZ, 3);
        Serial.println(" rad/s");
        Serial.println("----------------------------------------");
    }

    // ── 3. Actualizar pantalla (rotación interna cada 3 s) ──────
    actualizarPantalla(datos);
}
