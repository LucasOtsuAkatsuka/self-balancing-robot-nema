#include <Arduino.h>
#include <math.h>
#include "config.h"
#include "kalman.h"
#include "mpu6050.h"
#include "motors.h"

static KalmanFilter kalman;
static MPU6050_Data sensor_data;

static float  g_angle      = 0.0f;
static float  g_rate       = 0.0f;
static int16_t g_control_u = 0;
static bool   g_fallen     = false;

// ---------------------------------------------------------------------------
// TASK CORE 1: Controle LQR Super Preciso (Prioridade Máxima)
// ---------------------------------------------------------------------------
void taskControl(void *pvParameters) {
    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(CONTROL_PERIOD_MS);

    for(;;) {
        // 1. Lê o sensor e calcula dt (fixo em 0.005s por causa do FreeRTOS)
        float dt = CONTROL_PERIOD_MS / 1000.0f;
        mpu6050_read(&sensor_data);

        // 2. Atualiza Kalman
        float angle = kalman_update(&kalman, sensor_data.accel_angle, sensor_data.gyro_rate, dt);
        angle -= ANGLE_OFFSET;

        g_angle = angle;
        g_rate  = kalman.rate;

        // 3. Segurança: se tombar, corta a força
        if (fabsf(angle) > MAX_TILT_ANGLE) {
            motors_stop();
            g_fallen = true;
            g_control_u = 0;
            digitalWrite(PIN_LED_STATUS, LOW);
        } else {
            g_fallen = false;
            digitalWrite(PIN_LED_STATUS, HIGH);

            // 4. Controle LQR para Motores de Passo (Saída U = Velocidade)
            // O sinal LQR_K1 e K2 define se o robô foge da queda ou a acompanha.
            float u = -((LQR_K1 * angle) - (LQR_K2 * kalman.rate));

            g_control_u = (int16_t)u;

            // 5. Aplica nos motores (Sinal negativo inverte a direção para equilibrar)
            motors_set_speed(g_control_u, g_control_u);
        }

        // Aguarda exatos 5ms antes de repetir o loop
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

// ---------------------------------------------------------------------------
// TASK CORE 0: Telemetria e Prints (Prioridade Baixa)
// ---------------------------------------------------------------------------
void taskTelemetry(void *pvParameters) {
    for(;;) {
        if (g_fallen) {
            Serial.printf("Ang:%6.2f Rate:%7.2f Speed:%d [TOMBOU]\n", g_angle, g_rate, g_control_u);
        } else {
            Serial.printf("Ang:%6.2f Rate:%7.2f Speed:%d\n", g_angle, g_rate, g_control_u);
        }
        vTaskDelay(pdMS_TO_TICKS(100)); // Printa a 10 Hz
    }
}

// ---------------------------------------------------------------------------
// SETUP PRINCIPAL
// ---------------------------------------------------------------------------
void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println("\n==========================================");
    Serial.println("  Robo Auto-Equilibrio (FreeRTOS + NEMA 17)");
    Serial.println("==========================================");

    pinMode(PIN_LED_STATUS, OUTPUT);
    digitalWrite(PIN_LED_STATUS, LOW);

    // Inicializa MPU6050
    if (!mpu6050_init()) {
        Serial.println("[FATAL] MPU6050 parado!");
        while (true) delay(10);
    }

    Serial.println("\n>>> MANTENHA O ROBO PARADO NA VERTICAL <<<");
    delay(2000);
    mpu6050_calibrate(500);

    kalman_init(&kalman);
    motors_init();
    
    Serial.println("[OK] Motores prontos. Iniciando Tasks...");
    delay(1000);

    // Cria a Task de Controle no Core 1 (Core Principal)
    xTaskCreatePinnedToCore(
        taskControl, "ControlTask", 4096, NULL, 5, NULL, 1
    );

    // Cria a Task de Telemetria no Core 0 (Core Secundario/WiFi)
    xTaskCreatePinnedToCore(
        taskTelemetry, "TelemetryTask", 4096, NULL, 1, NULL, 0
    );
}

void loop() {
    // Como usamos o FreeRTOS com Tasks dedicadas, o loop do Arduino pode ficar vazio.
    vTaskDelete(NULL); 
}