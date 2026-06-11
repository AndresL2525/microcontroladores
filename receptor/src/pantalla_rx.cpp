#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "pantalla_rx.h"

// ============================================================
//  pantalla_rx.cpp  —  Receptor
// ============================================================

#define ANCHO           128
#define ALTO             64
#define RESET            -1
#define INTERVALO_VISTA 3000UL   // ms entre cambios de vista

static Adafruit_SSD1306 display(ANCHO, ALTO, &Wire, RESET);
static uint8_t vistaActual = 0;

void iniciarPantallaRX()
{
    // Wire.begin() se llama en setup() del main antes de los sensores
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("[OLED-RX] ERROR: No se detectó la pantalla.");
        while (true);
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("=== RECEPTOR ===");
    display.println("BMP280  + MPU6050");
    display.println("Esperando GPS...");
    display.display();

    Serial.println("[OLED-RX] Pantalla iniciada.");
}

// ── Vistas individuales ──────────────────────────────────────

static void vistaGPS(const DatosSensores &d)
{
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("=== GPS (TX) ===");

    if (d.gpsValido) {
        display.setCursor(0, 13);
        display.print("Lat: ");
        display.println(d.latitud, 4);

        display.setCursor(0, 23);
        display.print("Lon: ");
        display.println(d.longitud, 4);

        display.setCursor(0, 33);
        display.print("Alt: ");
        display.print(d.altitudGPS, 1);
        display.println(" m");

        display.setCursor(0, 43);
        display.print("Sat: ");
        display.println(d.satelites);
    } else {
        display.setCursor(0, 20);
        display.println("Sin fix GPS");
        display.setCursor(0, 33);
        display.print("Sat: ");
        display.println(d.satelites);
    }
    display.display();
}

static void vistaBMP280(const DatosSensores &d)
{
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("=== BMP280 ===");

    display.setCursor(0, 13);
    display.print("Temp: ");
    display.print(d.temperatura, 1);
    display.println(" C");

    display.setCursor(0, 25);
    display.print("Pres: ");
    display.print(d.presion, 1);
    display.println(" hPa");

    display.setCursor(0, 37);
    display.print("Alt : ");
    display.print(d.altitudBaro, 1);
    display.println(" m");

    display.display();
}

static void vistaMPU6050(const DatosSensores &d)
{
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("=== MPU6050 ===");

    display.setCursor(0, 12);
    display.print("Ax:");
    display.print(d.accelX, 1);
    display.print(" Ay:");
    display.println(d.accelY, 1);

    display.setCursor(0, 22);
    display.print("Az:");
    display.println(d.accelZ, 1);

    display.setCursor(0, 34);
    display.print("Gx:");
    display.print(d.giroX, 2);
    display.print(" Gy:");
    display.println(d.giroY, 2);

    display.setCursor(0, 44);
    display.print("Gz:");
    display.println(d.giroZ, 2);

    display.display();
}

// ── Función pública ──────────────────────────────────────────

void actualizarPantalla(const DatosSensores &datos)
{
    static unsigned long tUltimoCambio = 0;
    unsigned long ahora = millis();

    if (ahora - tUltimoCambio >= INTERVALO_VISTA) {
        tUltimoCambio = ahora;
        vistaActual = (vistaActual + 1) % 3;
    }

    switch (vistaActual) {
        case 0: vistaGPS(datos);     break;
        case 1: vistaBMP280(datos);  break;
        case 2: vistaMPU6050(datos); break;
    }
}
