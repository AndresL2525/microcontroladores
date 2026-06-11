#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include "espnow_rx.h"

// ============================================================
//  espnow_rx.cpp  —  Receptor
//
//  El callback de ESP-NOW corre en el contexto del driver WiFi,
//  por lo que solo copia los datos a un buffer y levanta una
//  bandera. El procesamiento real ocurre en el loop() principal,
//  donde es seguro acceder a sensores, Serial y pantalla.
// ============================================================

static DatosSensores bufferRx;
static volatile bool nuevoPaquete    = false;
static int           paquetesRecibidos = 0;

static void onDataRecv(const uint8_t *mac, const uint8_t *data, int len)
{
    if (len == sizeof(DatosSensores)) {
        memcpy(&bufferRx, data, sizeof(DatosSensores));
        nuevoPaquete = true;
        paquetesRecibidos++;
    } else {
        Serial.printf("[ESP-NOW] Paquete ignorado: tamaño inesperado (%d B)\n", len);
    }
}

void iniciarEspNowRX()
{
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();

    Serial.print("[ESP-NOW-RX] MAC de este receptor: ");
    Serial.println(WiFi.macAddress());
    Serial.println("  >>> Copiar esta MAC en espnow_tx.cpp del transmisor <<<");

    if (esp_now_init() != ESP_OK) {
        Serial.println("[ESP-NOW-RX] ERROR: no se pudo inicializar.");
        while (true);
    }

    esp_now_register_recv_cb(onDataRecv);
    Serial.println("[ESP-NOW-RX] Receptor listo. Esperando paquetes...");
}

bool hayNuevoPaquete(DatosSensores &destino)
{
    if (!nuevoPaquete)
        return false;

    // Copia atómica: deshabilitar interrupciones brevemente
    noInterrupts();
    destino      = bufferRx;
    nuevoPaquete = false;
    interrupts();

    return true;
}

int getPaquetesRecibidos()
{
    return paquetesRecibidos;
}
