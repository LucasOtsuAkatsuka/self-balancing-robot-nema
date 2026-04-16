// =============================================================================
// motors.h — Driver Non-Blocking para DRV8825 via Hardware Timer
// =============================================================================
#ifndef MOTORS_H
#define MOTORS_H

#include <stdint.h>

void motors_init(void);

// Define a velocidade alvo em passos por segundo (negativo = ré, positivo = frente)
void motors_set_speed(int16_t speed_l, int16_t speed_r);

void motors_stop(void);

#endif