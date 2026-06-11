#pragma once
#include "datos_sensores.h"

// ============================================================
//  espnow_tx.h  —  Transmisor
//
//  PASO OBLIGATORIO antes de compilar:
//  1. Encender el ESP32 receptor
//  2. Ejecutar en él una rutina que imprima WiFi.macAddress()
//  3. Copiar esa dirección en MAC_RECEPTOR (abajo en el .cpp)
// ============================================================

void iniciarEspNowTX();

// Envía la estructura al receptor. Devuelve true si el envío
// fue aceptado por la capa de enlace (ACK recibido).
bool enviarDatos(const DatosSensores &datos);

// Número total de paquetes enviados desde el arranque
int  getPaquetesEnviados();

// Resultado del último intento de envío
bool getUltimoEnvioExitoso();
