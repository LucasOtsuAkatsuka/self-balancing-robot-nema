#include <Arduino.h>
#include "config.h"
#include "motors.h"

void setup() {
    Serial.begin(115200);
    delay(500);
    motors_init();
    Serial.println("Teste de forca");
}

void loop() {
    Serial.println("So MOTOR A - PWM 100");
    motors_set(115, 0);
    delay(2000);

    Serial.println("So MOTOR A - PWM 150");
    motors_set(150, 0);
    delay(2000);

    Serial.println("So MOTOR A - PWM 200");
    motors_set(200, 0);
    delay(2000);

    Serial.println("Parado");
    motors_set(0, 0);
    delay(1000);

    Serial.println("So MOTOR B - PWM 100");
    motors_set(0, 115);
    delay(2000);

    Serial.println("So MOTOR B - PWM 150");
    motors_set(0, 150);
    delay(2000);

    Serial.println("So MOTOR B - PWM 200");
    motors_set(0, 200);
    delay(2000);

    Serial.println("Parado");
    motors_set(0, 0);
    delay(1000);
}