// =============================================================================
// kalman.h — Filtro de Kalman 1D para fusão acelerômetro + giroscópio
// =============================================================================
#ifndef KALMAN_H
#define KALMAN_H

typedef struct {
    float angle;       // Ângulo estimado (graus)
    float bias;        // Viés do giroscópio (graus/s)
    float rate;        // Taxa angular sem viés (graus/s)
    float P[2][2];     // Matriz de covariância
    float Q_angle;
    float Q_bias;
    float R_measure;
} KalmanFilter;

void kalman_init(KalmanFilter *kf);
float kalman_update(KalmanFilter *kf, float accel_angle, float gyro_rate, float dt);

#endif
