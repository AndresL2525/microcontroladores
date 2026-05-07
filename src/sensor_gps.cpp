#include <Arduino.h>
#include <TinyGPS++.h>

#include "sensor_gps.h"

TinyGPSPlus gps;

// Usamos UART2 del ESP32
HardwareSerial SerialGPS(2);

// Pines recomendados
const int GPS_RX = 16; // RX del ESP32, conectar al TX del GPS
const int GPS_TX = 17; // TX del ESP32, conectar al RX del GPS

void iniciarGPS()
{
    Serial.println("Iniciando GPS...");

    SerialGPS.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);

    Serial.println("GPS iniciado correctamente.");
    Serial.println("Esperando senal satelital...");
}

void leerGPS()
{
    while (SerialGPS.available() > 0)
    {
        gps.encode(SerialGPS.read());
    }

    Serial.println("----- GPS -----");

    if (gps.location.isValid())
    {
        Serial.print("Latitud: ");
        Serial.println(gps.location.lat(), 6);

        Serial.print("Longitud: ");
        Serial.println(gps.location.lng(), 6);
    }
    else
    {
        Serial.println("Ubicacion no valida aun.");
    }

    if (gps.altitude.isValid())
    {
        Serial.print("Altitud GPS: ");
        Serial.print(gps.altitude.meters());
        Serial.println(" m");
    }
    else
    {
        Serial.println("Altitud GPS no valida aun.");
    }

    if (gps.satellites.isValid())
    {
        Serial.print("Satelites: ");
        Serial.println(gps.satellites.value());
    }
    else
    {
        Serial.println("Satelites: sin datos.");
    }
}