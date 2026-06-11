#pragma once
#include "datos_sensores.h"

// ============================================================
//  pantalla_rx.h  —  Receptor
//  OLED SSD1306 128×64  I2C: SDA=21, SCL=22, dirección 0x3C
//
//  El receptor muestra 3 vistas rotativas (cada 3 s):
//    0 → GPS recibido del transmisor
//    1 → BMP280: temperatura, presión, altitud barométrica
//    2 → MPU6050: aceleración y velocidad angular
// ============================================================

void iniciarPantallaRX();

// Llama internamente a las vistas según el tiempo transcurrido.
// Debe invocarse en cada loop().
void actualizarPantalla(const DatosSensores &datos);
