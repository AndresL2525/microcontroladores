#pragma once

// ============================================================
//  datos_sensores.h
//  Estructura compartida entre transmisor y receptor.
//  IMPORTANTE: este archivo debe ser IDÉNTICO en ambos proyectos.
//  Tamaño total: ~52 bytes (dentro del límite de 250 B de ESP-NOW)
// ============================================================

struct DatosSensores {
    // --- GPS (adquirido en el transmisor) ---
    double latitud;       // grados decimales
    double longitud;      // grados decimales
    float  altitudGPS;    // metros
    int    satelites;     // cantidad de satélites visibles
    bool   gpsValido;     // true si el fix es válido

    // --- BMP280 (adquirido en el receptor) ---
    // Nota: estos campos viajan vacíos en el paquete enviado por
    // el transmisor; el receptor los rellena localmente tras recibir.
    float temperatura;    // °C
    float presion;        // hPa
    float altitudBaro;    // metros

    // --- MPU6050 (adquirido en el receptor) ---
    float accelX;         // m/s²
    float accelY;
    float accelZ;
    float giroX;          // rad/s
    float giroY;
    float giroZ;
};
