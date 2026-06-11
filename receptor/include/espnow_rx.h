#pragma once
#include "datos_sensores.h"

// ============================================================
//  espnow_rx.h  —  Receptor
// ============================================================

void iniciarEspNowRX();

// Devuelve true si llegó un nuevo paquete desde la última llamada.
// Copia los datos recibidos en 'destino' y baja la bandera.
bool hayNuevoPaquete(DatosSensores &destino);

// Número total de paquetes recibidos correctamente
int getPaquetesRecibidos();
