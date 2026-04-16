#include <Arduino.h>
#include "config.h"
#include "motors.h"

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("Teste motores direto");
    motors_init();
}

void loop() {
    Serial.println("Frente 200");
    motors_set(200, 200);
    delay(2000);

    Serial.println("Parado");
    motors_set(0, 0);
    delay(1000);

    Serial.println("Re -200");
    motors_set(-200, -200);
    delay(2000);

    Serial.println("Parado");
    motors_set(0, 0);
    delay(1000);
}