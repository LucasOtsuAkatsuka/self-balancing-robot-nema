// =============================================================================
// main.cpp — Robô de Autoequilíbrio Completo com LED de Status
// =============================================================================
#include <Arduino.h>
#include "config.h"
#include "kalman.h"
#include "mpu6050.h"
#include "motors.h"

// ---------------------------------------------------------------------------
// Variáveis globais para partilhar dados entre os núcleos do processador
// ---------------------------------------------------------------------------
static volatile float g_angle     = 0.0f;
static volatile float g_rate      = 0.0f;
static volatile float g_control_u = 0.0f;
static volatile bool  g_fallen    = false;

// ---------------------------------------------------------------------------
// Instâncias do Sensor e do Filtro
// ---------------------------------------------------------------------------
static KalmanFilter kalman;
static MPU6050_Data sensor_data;

// ---------------------------------------------------------------------------
// Task de Controlo — Core 1, prioridade máxima, 200 Hz
// ---------------------------------------------------------------------------
void taskControl(void *pv) {
    (void)pv;
    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(CONTROL_PERIOD_MS);

    // Variáveis para o piscar do LED
    int contador_led = 0;
    bool estado_led = false;

    while (true) {
        // 1. Lê o Sensor
        mpu6050_read(&sensor_data);

        // 2. Atualiza o Filtro de Kalman
        float dt = (float)CONTROL_PERIOD_MS / 1000.0f;
        float angulo_atual = kalman_update(&kalman, sensor_data.accel_angle, sensor_data.gyro_rate, dt);

        // Subtrai o ponto de equilíbrio natural
        angulo_atual -= ANGLE_OFFSET;

        // 3. Verifica Segurança (se caiu)
        if (abs(angulo_atual) > MAX_TILT_ANGLE) {
            motors_stop();
            g_fallen = true;
            g_angle = angulo_atual;
            g_control_u = 0.0f;

            // Se tombou, desliga o LED de status
            #ifdef PIN_LED_STATUS
                digitalWrite(PIN_LED_STATUS, LOW);
            #endif
            
        } else {
            g_fallen = false;

            // Lógica do LED: Pisca enquanto o controlo está a tentar equilibrar
            // 20 ciclos de 5ms = 100ms para alternar
            #ifdef PIN_LED_STATUS
                if (++contador_led >= 20) {
                    estado_led = !estado_led;
                    digitalWrite(PIN_LED_STATUS, estado_led);
                    contador_led = 0;
                }
            #endif

            // 4. Calcula o Controlo (LQR / PD)
            float sinal_controlo = -(LQR_K1 * angulo_atual + LQR_K2 * kalman.rate);

            // 5. Atua nos Motores
            motors_set(sinal_controlo, sinal_controlo);

            // Atualiza as variáveis globais para a telemetria poder ler
            g_angle = angulo_atual;
            g_rate = kalman.rate;
            g_control_u = sinal_controlo;
        }

        // Aguarda exatamente até ao próximo ciclo
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

// ---------------------------------------------------------------------------
// Task de Telemetria — Core 0, prioridade baixa, 20 Hz
// ---------------------------------------------------------------------------
void taskTelemetry(void *pv) {
    (void)pv;
    const TickType_t xFrequency = pdMS_TO_TICKS(50); // 50ms = 20Hz

    while (true) {
        if (g_fallen) {
            Serial.println("ROBO TOMBOU! Motores desativados.");
        } else {
            Serial.print("Angulo:");
            Serial.print(g_angle);
            Serial.print(", Rate:");
            Serial.print(g_rate);
            Serial.print(", Controlo:");
            Serial.println(g_control_u);
        }
        vTaskDelay(xFrequency);
    }
}

// ---------------------------------------------------------------------------
// SETUP PRINCIPAL
// ---------------------------------------------------------------------------
void setup() {
    Serial.begin(115200);
    Serial.println("\n========================================");
    Serial.println(" Iniciando Sistema: Robô Autoequilíbrio ");
    Serial.println("========================================");

    // Configura os LEDs indicativos
#ifdef PIN_LED_POWER
    pinMode(PIN_LED_POWER, OUTPUT);
    digitalWrite(PIN_LED_POWER, HIGH);  // Acende LED a dizer que tem energia
#endif

#ifdef PIN_LED_STATUS
    pinMode(PIN_LED_STATUS, OUTPUT);
    digitalWrite(PIN_LED_STATUS, LOW);  // Começa apagado até ao controlo iniciar
#endif
    // Inicializa Sensor
    if (!mpu6050_init()) {
        Serial.println("[ERRO FATAL] Sensor MPU não encontrado!");
        while (true) { delay(10); } // Trava aqui
    }
    // Inicializa Motores DRV8833
    motors_init();
    Serial.println("[OK] Motores Inicializados");

    

    // Calibração
    Serial.println("\n>>> MANTENHA O ROBÔ IMÓVEL NA VERTICAL <<<");
    delay(2000);
    mpu6050_calibrate(500);
    Serial.println("[OK] Calibração concluída!");

    // Inicializa Kalman
    kalman_init(&kalman);

    Serial.println("\nA iniciar o controlo em 2 segundos...");
    delay(2000);

    // Cria a Task de Controlo no Core 1 (prioridade alta)
    xTaskCreatePinnedToCore(
        taskControl, "Control", 4096, NULL,
        configMAX_PRIORITIES - 1, NULL, 1
    );

#if ENABLE_TELEMETRY
    // Cria a Task de Telemetria no Core 0 (prioridade baixa)
    xTaskCreatePinnedToCore(
        taskTelemetry, "Telemetry", 2048, NULL,
        1, NULL, 0
    );
#endif
}

void loop() {
    vTaskDelay(portMAX_DELAY);
}