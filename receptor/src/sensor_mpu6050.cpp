#include <Arduino.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include "sensor_mpu6050.h"

// ============================================================
//  sensor_mpu6050.cpp  —  Receptor
// ============================================================

static Adafruit_MPU6050 mpu;

bool iniciarMPU6050()
{
    if (!mpu.begin()) {
        Serial.println("[MPU6050] ERROR: sensor no detectado en 0x68.");
        Serial.println("[MPU6050] Verificar: VCC, GND, SDA=21, SCL=22.");
        return false;
    }

    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

    Serial.println("[MPU6050] Iniciado. Rango: ±8g / ±500°/s / filtro 21 Hz.");
    return true;
}

void leerMPU6050(DatosSensores &datos)
{
    sensors_event_t accel, gyro, temp;
    mpu.getEvent(&accel, &gyro, &temp);

    datos.accelX = accel.acceleration.x;
    datos.accelY = accel.acceleration.y;
    datos.accelZ = accel.acceleration.z;
    datos.giroX  = gyro.gyro.x;
    datos.giroY  = gyro.gyro.y;
    datos.giroZ  = gyro.gyro.z;
}
