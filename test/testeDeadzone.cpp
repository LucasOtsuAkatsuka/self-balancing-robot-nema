#include <Arduino.h>
#include "config.h"
#include "motors.h"


void setup() {
    Serial.begin(115200);
    pinMode(25, OUTPUT);
    digitalWrite(25, HIGH);  // Acorda o DRV8833
    Serial.println("SLEEP em HIGH");

    motors_init();
    delay(2000);
    Serial.println("Testando dead zone...");
}


void loop() {
    Serial.println("Motor A FRENTE - PWM 200");
    ledcWrite(0, 200);  // AIN1
    ledcWrite(1, 0);    // AIN2
    ledcWrite(2, 0);
    ledcWrite(3, 0);
    delay(2000);

    Serial.println("Motor A RE - PWM 200");
    ledcWrite(0, 0);
    ledcWrite(1, 200);
    ledcWrite(2, 0);
    ledcWrite(3, 0);
    delay(2000);

    Serial.println("Motor B FRENTE - PWM 200");
    ledcWrite(0, 0);
    ledcWrite(1, 0);
    ledcWrite(2, 200);
    ledcWrite(3, 0);
    delay(2000);

    Serial.println("Motor B RE - PWM 200");
    ledcWrite(0, 0);
    ledcWrite(1, 0);
    ledcWrite(2, 0);
    ledcWrite(3, 200);
    delay(2000);

    Serial.println("AMBOS PARADOS");
    ledcWrite(0, 0); ledcWrite(1, 0); ledcWrite(2, 0); ledcWrite(3, 0);
    delay(1000);
}
