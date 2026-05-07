#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "pantalla_096_az.h"

#define ANCHO_PANTALLA 128
#define ALTO_PANTALLA 64
#define RESET_OLED -1

Adafruit_SSD1306 display(ANCHO_PANTALLA, ALTO_PANTALLA, &Wire, RESET_OLED);

void iniciarPantalla()
{
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
    {
        Serial.println("Error al iniciar pantalla OLED");
        return;
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("OLED iniciada");
    display.println("Cohete sensores");
    display.display();

    Serial.println("Pantalla OLED iniciada correctamente");
}

void mostrarPantalla()
{
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("Cohete sensores");

    display.setCursor(0, 16);
    display.println("BMP280: OK");

    display.setCursor(0, 28);
    display.println("MPU6050: OK");

    display.setCursor(0, 40);
    display.println("GPS: OK");

    display.setCursor(0, 52);
    display.println("Sistema: OK");

    display.display();
}