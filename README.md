# 🚀 HIDROCHALLENGE 2026 – Sistema de Telemetría con ESP-NOW

<div align="center">

![ESP32](https://img.shields.io/badge/ESP32-Espressif-blue?logo=espressif&logoColor=white)
![ESP-NOW](https://img.shields.io/badge/Protocol-ESP--NOW-brightgreen)
![C++](https://img.shields.io/badge/Language-C%2B%2B-blue)
![PlatformIO](https://img.shields.io/badge/PlatformIO-IDE-orange)
![GitHub](https://img.shields.io/badge/Version%20Control-GitHub-black)

**Estación terrena + módulo de telemetría para cohete hidropropulsado**  
*Universidad del Cauca – Microcontroladores*

</div>

---

## 📖 Descripción

Sistema de telemetría completo para la competencia **HIDROCHALLENGE COLOMBIA 2026** (categoría universidades). Consta de dos módulos:

- **🧭 Transmisor (a bordo del cohete)**:  
  Módulo GPS (UART) que envía latitud, longitud, altitud y número de satélites vía **ESP-NOW**.

- **📡 Receptor (estación terrena)**:  
  Integra sensores **BMP280** (temperatura, presión, altitud barométrica) y **MPU6050** (aceleración 3D + giroscopio), pantalla **OLED SSD1306** y comunicación ESP‑NOW para recibir los datos GPS.

Todos los datos se fusionan en una estructura compartida (`DatosSensores`) y se muestran localmente en la OLED con rotación automática cada 3 segundos, además de enviarse al monitor serie para depuración.

---

## ✅ Funcionalidades cumplidas

| Área | Funcionalidad | Estado |
|------|---------------|--------|
| **Comunicación** | Enlace inalámbrico ESP‑NOW (hasta 80 m) | ✅ |
| **GPS (TX)** | Latitud, longitud, altitud, satélites, validez | ✅ |
| **BMP280 (RX)** | Temperatura, presión atmosférica, altitud barométrica | ✅ |
| **MPU6050 (RX)** | Aceleración lineal (X,Y,Z) y velocidad angular (rad/s) | ✅ |
| **OLED (RX)** | Visualización local con 3 vistas rotativas | ✅ |
| **Arquitectura** | Código modular con archivos `.h` y estructura de datos compartida | ✅ |
| **Monitoreo** | Salida por puerto serie con todos los datos | ✅ |
| **Requisitos misión** | 100% de los requisitos HIDROCHALLENGE 2026 | ✅ |

---

## 🧩 Arquitectura del software
