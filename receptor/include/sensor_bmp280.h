#pragma once
#include "datos_sensores.h"

// ============================================================
//  sensor_bmp280.h  —  Receptor
//  BMP280 vía I2C: SDA=21, SCL=22, dirección 0x76
// ============================================================

// Devuelve false si el sensor no responde en la inicialización
bool iniciarBMP280();

// Lee temperatura, presión y altitud barométrica.
// Llama a Wire.begin() ya debe haberse ejecutado antes.
void leerBMP280(DatosSensores &datos);
