#include <Arduino.h>
#include <TinyGPS++.h>
#include "sensor_gps.h"

// ============================================================
//  sensor_gps.cpp  —  Transmisor
// ============================================================

static TinyGPSPlus  gps;
static HardwareSerial SerialGPS(2);

static double latitud   = 0.0;
static double longitud  = 0.0;
static double altitud   = 0.0;
static int    satelites = 0;
static bool   valido    = false;

void iniciarGPS()
{
    SerialGPS.begin(9600, SERIAL_8N1, 16, 17);
    Serial.println("[GPS] Iniciado. Esperando señal satelital...");
}

void leerGPS()
{
    // Consume todos los caracteres disponibles sin bloquear
    while (SerialGPS.available())
        gps.encode(SerialGPS.read());

    // Actualizar variables locales solo cuando hay datos nuevos
    if (gps.location.isUpdated()) {
        latitud  = gps.location.lat();
        longitud = gps.location.lng();
    }
    if (gps.altitude.isUpdated())
        altitud = gps.altitude.meters();
    if (gps.satellites.isUpdated())
        satelites = gps.satellites.value();

    valido = gps.location.isValid();
}

void obtenerDatosGPS(DatosSensores &datos)
{
    datos.latitud    = latitud;
    datos.longitud   = longitud;
    datos.altitudGPS = (float)altitud;
    datos.satelites  = satelites;
    datos.gpsValido  = valido;
}
