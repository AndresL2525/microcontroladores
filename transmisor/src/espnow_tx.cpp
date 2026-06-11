#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include "espnow_tx.h"

// ============================================================
//  espnow_tx.cpp  —  Transmisor
//
//  *** CONFIGURAR ANTES DE USAR ***
//  Reemplazar los bytes de MAC_RECEPTOR con la dirección MAC
//  real del ESP32 receptor. Para obtenerla, cargar en el receptor
//  este sketch mínimo y leer el Serial Monitor:
//
//      #include <WiFi.h>
//      void setup() {
//          Serial.begin(115200);
//          WiFi.mode(WIFI_STA);
//          Serial.println(WiFi.macAddress());
//      }
//      void loop() {}
// ============================================================

// >>> CAMBIAR AQUÍ con la MAC del receptor <<<
static uint8_t MAC_RECEPTOR[] = { 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF };

static int  paquetesEnviados   = 0;
static bool ultimoEnvioExitoso = false;

// Callback: se ejecuta cuando el driver WiFi confirma envío o fallo
static void onDataSent(const uint8_t *macAddr, esp_now_send_status_t status)
{
    ultimoEnvioExitoso = (status == ESP_NOW_SEND_SUCCESS);

    if (ultimoEnvioExitoso) {
        Serial.print("[ESP-NOW] Paquete #");
        Serial.print(paquetesEnviados);
        Serial.println(" enviado correctamente.");
    } else {
        Serial.println("[ESP-NOW] FALLO en el envío del último paquete.");
    }
}

void iniciarEspNowTX()
{
    // WiFi en modo estación sin conectarse a ninguna red
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();

    if (esp_now_init() != ESP_OK) {
        Serial.println("[ESP-NOW] ERROR: no se pudo inicializar.");
        while (true);
    }

    esp_now_register_send_cb(onDataSent);

    // Registrar el receptor como peer
    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, MAC_RECEPTOR, 6);
    peer.channel = 0;      // 0 = canal WiFi actual
    peer.encrypt = false;  // Sin cifrado (activar si se requiere seguridad)

    if (esp_now_add_peer(&peer) != ESP_OK) {
        Serial.println("[ESP-NOW] ERROR: no se pudo registrar el receptor como peer.");
        while (true);
    }

    Serial.println("[ESP-NOW] Transmisor listo.");
    Serial.print("[ESP-NOW] MAC destino: ");
    for (int i = 0; i < 6; i++) {
        if (i) Serial.print(":");
        Serial.printf("%02X", MAC_RECEPTOR[i]);
    }
    Serial.println();
}

bool enviarDatos(const DatosSensores &datos)
{
    esp_err_t resultado = esp_now_send(
        MAC_RECEPTOR,
        (const uint8_t *)&datos,
        sizeof(DatosSensores)
    );

    if (resultado == ESP_OK)
        paquetesEnviados++;

    return (resultado == ESP_OK);
}

int getPaquetesEnviados()
{
    return paquetesEnviados;
}

bool getUltimoEnvioExitoso()
{
    return ultimoEnvioExitoso;
}
