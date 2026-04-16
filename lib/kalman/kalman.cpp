// =============================================================================
// kalman.cpp — Filtro de Kalman 1D
// =============================================================================
#include "kalman.h"

void kalman_init(KalmanFilter *kf) {
    kf->angle = 0.0f;
    kf->bias  = 0.0f;
    kf->rate  = 0.0f;
    kf->P[0][0] = 0.0f;
    kf->P[0][1] = 0.0f;
    kf->P[1][0] = 0.0f;
    kf->P[1][1] = 0.0f;
    kf->Q_angle   = 0.001f;     // mantém
    kf->Q_bias    = 0.003f;     // mantém
    kf->R_measure = 0.01f;      // era 0.03 — reduzir 3x
}

float kalman_update(KalmanFilter *kf, float accel_angle, float gyro_rate, float dt) {
    // Predição
    kf->rate = gyro_rate - kf->bias;
    kf->angle += dt * kf->rate;

    kf->P[0][0] += dt * (dt*kf->P[1][1] - kf->P[0][1] - kf->P[1][0] + kf->Q_angle);
    kf->P[0][1] -= dt * kf->P[1][1];
    kf->P[1][0] -= dt * kf->P[1][1];
    kf->P[1][1] += kf->Q_bias * dt;

    // Atualização
    float y = accel_angle - kf->angle;
    float S = kf->P[0][0] + kf->R_measure;
    float K[2];
    K[0] = kf->P[0][0] / S;
    K[1] = kf->P[1][0] / S;

    kf->angle += K[0] * y;
    kf->bias  += K[1] * y;

    float P00 = kf->P[0][0];
    float P01 = kf->P[0][1];
    kf->P[0][0] -= K[0] * P00;
    kf->P[0][1] -= K[0] * P01;
    kf->P[1][0] -= K[1] * P00;
    kf->P[1][1] -= K[1] * P01;

    return kf->angle;
}
