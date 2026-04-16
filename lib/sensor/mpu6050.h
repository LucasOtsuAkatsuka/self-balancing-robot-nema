// =============================================================================
// mpu6050.h — Driver do sensor MPU6050 via I2C
// =============================================================================
#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>

typedef struct {
    int16_t ax, ay, az;
    int16_t gx, gy, gz;
    float accel_angle;  // Ângulo do acelerômetro (graus)
    float gyro_rate;    // Taxa angular do eixo Y do giroscópio (graus/s)
} MPU6050_Data;

bool mpu6050_init(void);
void mpu6050_read(MPU6050_Data *data);
void mpu6050_calibrate(uint16_t samples);

#endif
