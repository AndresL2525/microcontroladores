#pragma once
#include "datos_sensores.h"

// ============================================================
//  sensor_gps.h  —  Transmisor
//  GPS NEO-6M vía UART2 del ESP32
//  RX ESP32 = GPIO16  (conectar al TX del módulo GPS)
//  TX ESP32 = GPIO17  (conectar al RX del módulo GPS)
// ============================================================

void iniciarGPS();

// Debe llamarse en cada iteración del loop() para no perder
// caracteres NMEA. No bloquea.
void leerGPS();

// Rellena los campos GPS de la estructura recibida.
void obtenerDatosGPS(DatosSensores &datos);
