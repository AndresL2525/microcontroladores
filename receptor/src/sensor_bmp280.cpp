#include <Arduino.h>
#include <Adafruit_BMP280.h>
#include "sensor_bmp280.h"

// ============================================================
//  sensor_bmp280.cpp  —  Receptor
// ============================================================

// Presión de referencia al nivel del mar (hPa).
// Para mayor precisión, reemplazar con el valor local del día
// (obtenible de una estación meteorológica cercana).
static const float PRESION_REFERENCIA_HPA = 1013.25f;

static Adafruit_BMP280 bmp;

bool iniciarBMP280()
{
    if (!bmp.begin(0x76)) {
        Serial.println("[BMP280] ERROR: sensor no detectado en 0x76.");
        return false;
    }

    // Configuración de oversampling y filtro recomendada para altimetría
    bmp.setSampling(
        Adafruit_BMP280::MODE_NORMAL,
        Adafruit_BMP280::SAMPLING_X2,   // temperatura
        Adafruit_BMP280::SAMPLING_X16,  // presión
        Adafruit_BMP280::FILTER_X16,
        Adafruit_BMP280::STANDBY_MS_500
    );

    Serial.println("[BMP280] Iniciado correctamente.");
    return true;
}

void leerBMP280(DatosSensores &datos)
{
    datos.temperatura  = bmp.readTemperature();
    datos.presion      = bmp.readPressure() / 100.0f;  // Pa → hPa
    datos.altitudBaro  = bmp.readAltitude(PRESION_REFERENCIA_HPA);
}
