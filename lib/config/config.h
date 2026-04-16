// =============================================================================
// config.h — Parâmetros do Robô de Autoequilíbrio (Versão NEMA 17 + DRV8825)
// =============================================================================
#ifndef CONFIG_H
#define CONFIG_H

// ---------------------------------------------------------------------------
// Pinos — I2C do MPU6050
// ---------------------------------------------------------------------------
#define PIN_SDA        21
#define PIN_SCL        22
#define MPU6050_ADDR   0x68

// ---------------------------------------------------------------------------
// Pinos — DRV8825 (Motores de Passo)
// ---------------------------------------------------------------------------
#define PIN_STEP_L     26   // Passo Motor Esquerdo
#define PIN_DIR_L      27   // Direção Motor Esquerdo
#define PIN_STEP_R     32   // Passo Motor Direito
#define PIN_DIR_R      33   // Direção Motor Direito
#define PIN_EN         25   // Enable (Opcional, desliga a força se o robô cair)

// ---------------------------------------------------------------------------
// Pinos — LEDs indicadores
// ---------------------------------------------------------------------------
#define PIN_LED_STATUS 2    // Pisca quando o controle está ativo

// ---------------------------------------------------------------------------
// Configurações do Motor de Passo (1/4 Microstepping)
// ---------------------------------------------------------------------------
// Frequência do Timer ISR em Hz (20kHz = ciclo de 50us)
#define STEPPER_TIMER_FREQ 20000 
// Velocidade máxima permitida em Passos por Segundo
#define MAX_STEPS_SEC      4000  

// ---------------------------------------------------------------------------
// GANHOS LQR — *ATENÇÃO*: Os ganhos mudam muito de motores DC para Passo!
// Estes são valores iniciais recomendados. Você precisará ajustá-los.
// ---------------------------------------------------------------------------
#define LQR_K1  150.0f
#define LQR_K2  70.0f

#define CONTROL_SCALE 0.25f

// ---------------------------------------------------------------------------
// Limites e Offsets
// ---------------------------------------------------------------------------
#define ANGLE_OFFSET     0.20f    // Ponto de equilíbrio exato
#define MAX_TILT_ANGLE   40.0f   // Graus para desligar por segurança

// ---------------------------------------------------------------------------
// Período do loop de controle LQR (FreeRTOS)
// ---------------------------------------------------------------------------
#define CONTROL_PERIOD_MS  5    // 200 Hz

#endif // CONFIG_H