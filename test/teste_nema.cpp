#include <Arduino.h>
#include "config.h"
#include "motors.h"

void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println("\n==========================================");
    Serial.println("  Teste de Motores: 1 Volta Completa");
    Serial.println("==========================================");

    // Inicializa a interrupção de hardware dos motores
    motors_init();
    
    Serial.println("[OK] Motores prontos. Iniciando em 3 segundos...");
    delay(3000);
}

void loop() {
    // 800 passos/segundo durante 1000ms = Exatamente 1 volta em 1/4 de passo.
    int velocidade_passos_por_segundo = 800; 
    int tempo_da_volta_ms = 1000;

    // --- 1. GIRA UMA VOLTA PARA A FRENTE ---
    Serial.println("Girando 1 volta (FRENTE)...");
    motors_set_speed(velocidade_passos_por_segundo, velocidade_passos_por_segundo);
    delay(tempo_da_volta_ms); // Deixa o motor girar pelo tempo exato de 1 volta

    // --- 2. PAUSA ---
    Serial.println("Pausa...");
    motors_stop(); // Corta os pulsos e desliga a força (o motor esfria)
    delay(2000);   // Fica 2 segundos parado

    // --- 3. GIRA UMA VOLTA PARA TRÁS ---
    Serial.println("Girando 1 volta (TRAS)...");
    motors_set_speed(-velocidade_passos_por_segundo, -velocidade_passos_por_segundo);
    delay(tempo_da_volta_ms); // O sinal negativo (-) inverte a direção

    // --- 4. PAUSA E REPETE ---
    Serial.println("Pausa...");
    motors_stop();
    delay(2000);
}