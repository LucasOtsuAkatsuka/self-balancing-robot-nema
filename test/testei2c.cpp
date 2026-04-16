#include <Wire.h>
#include <Arduino.h>
#include "config.h"

void setup() {
      Serial.begin(115200);
        Wire.begin(21, 22);
        delay(500);
        Serial.println("I2C Scanner");
        for (uint8_t addr = 1; addr < 127; addr++) {
            Wire.beginTransmission(addr);
            if (Wire.endTransmission() == 0) {
            Serial.printf("Dispositivo encontrado em 0x%02X\n", addr);
            }
        }
        Serial.println("Fim da varredura");

        Serial.printf("Iniciando I2C em SDA=%d, SCL=%d\n", PIN_SDA, PIN_SCL);
        Wire.begin(PIN_SDA, PIN_SCL);
}
void loop() {}