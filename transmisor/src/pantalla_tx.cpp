#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "pantalla_tx.h"

// ============================================================
//  pantalla_tx.cpp  —  Transmisor
// ============================================================

#define ANCHO  128
#define ALTO    64
#define RESET   -1

static Adafruit_SSD1306 display(ANCHO, ALTO, &Wire, RESET);

void iniciarPantallaTX()
{
    Wire.begin(21, 22);

    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("[OLED-TX] ERROR: No se detectó la pantalla.");
        while (true);   // Detener si no hay pantalla
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("=== TRANSMISOR ===");
    display.println("Iniciando GPS...");
    display.println("ESP-NOW: listo");
    display.display();

    Serial.println("[OLED-TX] Pantalla iniciada.");
}

void mostrarGPS(const DatosSensores &d)
{
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("=== GPS ESP32 ===");

    if (d.gpsValido) {
        display.setCursor(0, 14);
        display.print("Lat: ");
        display.println(d.latitud, 4);

        display.setCursor(0, 24);
        display.print("Lon: ");
        display.println(d.longitud, 4);

        display.setCursor(0, 34);
        display.print("Alt: ");
        display.print(d.altitudGPS, 1);
        display.println(" m");

        display.setCursor(0, 44);
        display.print("Sat: ");
        display.println(d.satelites);
    } else {
        display.setCursor(0, 20);
        display.println("Esperando FIX...");
        display.setCursor(0, 35);
        display.print("Sat: ");
        display.println(d.satelites);
    }

    display.display();
}

void mostrarEstadoEnlace(int paquetesEnviados, bool ultimoExitoso)
{
    // Muestra una barra inferior de estado sin borrar toda la pantalla
    display.fillRect(0, 55, 128, 9, SSD1306_BLACK);
    display.setCursor(0, 56);
    display.print("TX #");
    display.print(paquetesEnviados);
    display.print(ultimoExitoso ? "  [OK]" : "  [FAIL]");
    display.display();
}
