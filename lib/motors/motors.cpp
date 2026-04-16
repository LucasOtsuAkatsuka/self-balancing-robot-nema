// =============================================================================
// motors.cpp — Geração de Passos (Step/Dir) em Segundo Plano
// =============================================================================
#include <Arduino.h>
#include "config.h"
#include "motors.h"

// Variáveis globais voláteis para o Interrupt
volatile int16_t g_speed_l = 0;
volatile int16_t g_speed_r = 0;

hw_timer_t * timer = NULL;

// ---------------------------------------------------------------------------
// Interrupção de Hardware (Roda 20.000 vezes por segundo)
// ---------------------------------------------------------------------------
void IRAM_ATTR onTimer() {
    static uint16_t acc_l = 0;
    static uint16_t acc_r = 0;

    // Garante que o pulso de STEP volte a LOW rapidamente
    digitalWrite(PIN_STEP_L, LOW);
    digitalWrite(PIN_STEP_R, LOW);

    // Motor Esquerdo
    if (g_speed_l != 0) {
        acc_l += abs(g_speed_l);
        if (acc_l >= STEPPER_TIMER_FREQ) {
            acc_l -= STEPPER_TIMER_FREQ;
            digitalWrite(PIN_DIR_L, g_speed_l > 0 ? HIGH : LOW);
            digitalWrite(PIN_STEP_L, HIGH); // Dispara o passo
        }
    }

    // Motor Direito
    if (g_speed_r != 0) {
        acc_r += abs(g_speed_r);
        if (acc_r >= STEPPER_TIMER_FREQ) {
            acc_r -= STEPPER_TIMER_FREQ;
            // A direção direita geralmente é espelhada. 
            // Se o robô girar no eixo, inverta HIGH e LOW aqui.
            digitalWrite(PIN_DIR_R, g_speed_r > 0 ? LOW : HIGH); 
            digitalWrite(PIN_STEP_R, HIGH); // Dispara o passo
        }
    }
}

void motors_init(void) {
    pinMode(PIN_STEP_L, OUTPUT);
    pinMode(PIN_DIR_L, OUTPUT);
    pinMode(PIN_STEP_R, OUTPUT);
    pinMode(PIN_DIR_R, OUTPUT);
    pinMode(PIN_EN, OUTPUT);

    digitalWrite(PIN_EN, HIGH); // HIGH no pino EN do DRV8825 desliga a força
    
    // Compatibilidade de Timer para ESP32 Core v2.x e v3.x
    #if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
        timer = timerBegin(1000000); // 1MHz
        timerAttachInterrupt(timer, &onTimer);
        timerAlarm(timer, 1000000 / STEPPER_TIMER_FREQ, true, 0);
    #else
        timer = timerBegin(0, 80, true); // 1MHz
        timerAttachInterrupt(timer, &onTimer, true);
        timerAlarmWrite(timer, 1000000 / STEPPER_TIMER_FREQ, true);
        timerAlarmEnable(timer);
    #endif

    motors_stop();
}

void motors_set_speed(int16_t speed_l, int16_t speed_r) {
    digitalWrite(PIN_EN, LOW); // LOW ativa a força no DRV8825

    // Trava nos limites de velocidade
    g_speed_l = constrain(speed_l, -MAX_STEPS_SEC, MAX_STEPS_SEC);
    g_speed_r = constrain(speed_r, -MAX_STEPS_SEC, MAX_STEPS_SEC);
}

void motors_stop(void) {
    g_speed_l = 0;
    g_speed_r = 0;
    digitalWrite(PIN_EN, HIGH); // Corta a corrente para não aquecer à toa
}