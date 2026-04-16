// =============================================================================
// main.cpp — Teste Isolado do Sensor MPU6050 + Filtro de Kalman
// =============================================================================
#include <Arduino.h>
#include "config.h"
#include "mpu6050.h"
#include "kalman.h"

// Instâncias globais
static KalmanFilter kalman;
static MPU6050_Data sensor_data;

unsigned long tempo_anterior = 0;

void setup() {
    Serial.begin(115200);
    Serial.println("\n==================================");
    Serial.println("   Teste de Sensor MPU6050        ");
    Serial.println("==================================");

    // Inicializa o sensor
    if (!mpu6050_init()) {
        Serial.println("[ERRO] MPU6050 não encontrado!");
        Serial.println("Verifique as ligações: SDA (21), SCL (22), VCC (3.3V) e GND.");
        while (true) { delay(10); } // Fica preso aqui se falhar
    }

    // Calibração
    Serial.println("\nA calibrar o giroscópio...");
    Serial.println("MANTENHA O SENSOR IMÓVEL NA POSIÇÃO DE EQUILÍBRIO!");
    delay(2000); // Tempo para largar a placa
    
    mpu6050_calibrate(500);
    Serial.println("[OK] Calibração concluída!");

    // Inicializa o Filtro de Kalman
    kalman_init(&kalman);

    tempo_anterior = millis();
    Serial.println("\nA iniciar a leitura de dados...");
    delay(1000);
}

void loop() {
    unsigned long tempo_atual = millis();
    
    // Respeita o período de controlo (ex: 5ms para 200Hz)
    if ((tempo_atual - tempo_anterior) >= CONTROL_PERIOD_MS) {
        float dt = (tempo_atual - tempo_anterior) / 1000.0f;
        tempo_anterior = tempo_atual;

        // 1. Lê os dados brutos do sensor
        mpu6050_read(&sensor_data);

        // 2. Aplica o Filtro de Kalman
        float angulo_filtrado = kalman_update(&kalman, sensor_data.accel_angle, sensor_data.gyro_rate, dt);

        // 3. Imprime os dados (a cada 50ms para não sobrecarregar a porta série)
        static int contador_print = 0;
        if (++contador_print >= 10) {
            // Formato compatível com o "Serial Plotter" (Gráfico)
            Serial.print("Angulo_Acelerometro:"); 
            Serial.print(sensor_data.accel_angle);
            Serial.print(",");
            Serial.print("Angulo_Filtrado_Kalman:"); 
            Serial.println(angulo_filtrado);
            
            contador_print = 0;
        }
    }
}