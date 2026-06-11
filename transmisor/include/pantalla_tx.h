#pragma once
#include "datos_sensores.h"

// ============================================================
//  pantalla_tx.h  —  Transmisor
//  OLED SSD1306 128×64  I2C: SDA=21, SCL=22, dirección 0x3C
//  Muestra estado GPS y confirmación de envío ESP-NOW
// ============================================================

void iniciarPantallaTX();

// Vista GPS: coordenadas, altitud, satélites
void mostrarGPS(const DatosSensores &datos);

// Estado del enlace: paquetes enviados y resultado del último envío
void mostrarEstadoEnlace(int paquetesEnviados, bool ultimoExitoso);
