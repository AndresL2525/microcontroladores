#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

#include "sensor_mpu6050.h"

Adafruit_MPU6050 mpu;

void iniciarMPU6050()
{
    Serial.println("Iniciando MPU6050...");

    // En ESP32 normalmente SDA = 21 y SCL = 22
    Wire.begin(21, 22);

    if (!mpu.begin())
    {
        Serial.println("ERROR: No se detecto el MPU6050.");
        Serial.println("Revisa conexiones: VCC, GND, SDA=21, SCL=22.");
        return;
    }

    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

    Serial.println("MPU6050 iniciado correctamente.");
}

void leerMPU6050()
{
    sensors_event_t aceleracion;
    sensors_event_t giroscopio;
    sensors_event_t temperatura;

    mpu.getEvent(&aceleracion, &giroscopio, &temperatura);

    Serial.println("----- MPU6050 -----");

    Serial.print("Aceleracion X: ");
    Serial.print(aceleracion.acceleration.x);
    Serial.println(" m/s^2");

    Serial.print("Aceleracion Y: ");
    Serial.print(aceleracion.acceleration.y);
    Serial.println(" m/s^2");

    Serial.print("Aceleracion Z: ");
    Serial.print(aceleracion.acceleration.z);
    Serial.println(" m/s^2");

    Serial.print("Giro X: ");
    Serial.print(giroscopio.gyro.x);
    Serial.println(" rad/s");

    Serial.print("Giro Y: ");
    Serial.print(giroscopio.gyro.y);
    Serial.println(" rad/s");

    Serial.print("Giro Z: ");
    Serial.print(giroscopio.gyro.z);
    Serial.println(" rad/s");

    Serial.print("Temperatura MPU: ");
    Serial.print(temperatura.temperature);
    Serial.println(" C");
}