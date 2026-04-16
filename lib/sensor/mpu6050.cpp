// =============================================================================
// mpu6050.cpp — Driver I2C direto (sem biblioteca externa)
//
// Configuração:
//   Acelerômetro: ±2g  (16384 LSB/g)
//   Giroscópio:   ±250°/s (131 LSB/°/s)
//   DLPF:         ~44Hz
// =============================================================================
#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include "config.h"
#include "mpu6050.h"

static float gyro_offset_y = 0.0f;

static const float ACCEL_SCALE = 16384.0f;
static const float GYRO_SCALE  = 131.0f;

#define REG_PWR_MGMT_1    0x6B
#define REG_SMPLRT_DIV    0x19
#define REG_CONFIG        0x1A
#define REG_GYRO_CONFIG   0x1B
#define REG_ACCEL_CONFIG  0x1C
#define REG_ACCEL_XOUT_H  0x3B
#define REG_WHO_AM_I      0x75

static void write_reg(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

static uint8_t read_reg(uint8_t reg) {
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom((uint8_t)MPU6050_ADDR, (uint8_t)1);
    return Wire.read();
}

bool mpu6050_init(void) {
    Wire.begin(PIN_SDA, PIN_SCL);
    Wire.setClock(100000);   // começa lento — mude para 400000 depois
    delay(500);              // era 100, aumenta para 500

    Serial.printf("I2C iniciado em SDA=%d, SCL=%d\n", PIN_SDA, PIN_SCL);

    // Tenta ler WHO_AM_I algumas vezes antes de desistir
    uint8_t who = 0;
    for (int i = 0; i < 5; i++) {
        who = read_reg(REG_WHO_AM_I);
        Serial.printf("Tentativa %d: WHO_AM_I = 0x%02X\n", i+1, who);
        if (who == 0x68 || who == 0x98) break;
        delay(100);
    }

    if (who != 0x68 && who != 0x70) {
        Serial.printf("[ERRO] MPU6050 nao respondeu. WHO_AM_I = 0x%02X\n", who);
        return false;
    }

    write_reg(REG_PWR_MGMT_1, 0x01);   // Wake up, clock PLL
    delay(10);
    write_reg(REG_SMPLRT_DIV, 4);      // 200 Hz
    write_reg(REG_CONFIG, 0x02);       // DLPF ~44Hz
    write_reg(REG_GYRO_CONFIG, 0x00);  // ±250°/s
    write_reg(REG_ACCEL_CONFIG, 0x00); // ±2g

    Serial.println("[OK] MPU6050 inicializado");
    return true;
}

void mpu6050_read(MPU6050_Data *data) {
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(REG_ACCEL_XOUT_H);
    Wire.endTransmission(false);
    Wire.requestFrom((uint8_t)MPU6050_ADDR, (uint8_t)14, (uint8_t)true);

    data->ax = (int16_t)(Wire.read() << 8 | Wire.read());
    data->ay = (int16_t)(Wire.read() << 8 | Wire.read());
    data->az = (int16_t)(Wire.read() << 8 | Wire.read());
    Wire.read(); Wire.read();  // temperatura (ignorada)
    data->gx = (int16_t)(Wire.read() << 8 | Wire.read());
    data->gy = (int16_t)(Wire.read() << 8 | Wire.read());
    data->gz = (int16_t)(Wire.read() << 8 | Wire.read());

    // Ângulo do acelerômetro no eixo de tombamento
    float ax_g = (float)data->ax / ACCEL_SCALE;
    float az_g = (float)data->az / ACCEL_SCALE;
    data->accel_angle = atan2f(ax_g, az_g) * (180.0f / M_PI);

    // Taxa angular do giroscópio (eixo Y)
    data->gyro_rate = ((float)data->gy / GYRO_SCALE) - gyro_offset_y;
}

void mpu6050_calibrate(uint16_t samples) {
    Serial.println("Calibrando giroscopio — mantenha o robo PARADO!");

    float sum_y = 0;
    MPU6050_Data temp;

    for (uint16_t i = 0; i < samples; i++) {
        mpu6050_read(&temp);
        sum_y += (float)temp.gy / GYRO_SCALE;
        delay(3);
    }

    gyro_offset_y = sum_y / (float)samples;
    Serial.printf("Offset giroscopio Y: %.3f graus/s\n", gyro_offset_y);
}
