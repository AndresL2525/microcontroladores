#pragma once
#include "datos_sensores.h"

// ============================================================
//  sensor_mpu6050.h  —  Receptor
//  MPU6050 vía I2C: SDA=21, SCL=22, dirección 0x68
//  Rango: acelerómetro ±8g, giroscopio ±500°/s
//  Filtro de banda: 21 Hz
// ============================================================

// Devuelve false si el sensor no responde en la inicialización.
// Wire.begin() debe haberse llamado antes.
bool iniciarMPU6050();

// Lee aceleración (m/s²) y velocidad angular (rad/s) en tres ejes.
void leerMPU6050(DatosSensores &datos);
