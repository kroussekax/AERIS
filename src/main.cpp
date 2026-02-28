#include <Arduino.h>

constexpr int MQ2_PIN = 1;  // GPIO1

void setup() {
    Serial.begin(115200);

    analogReadResolution(12);   // 0–4095
}

void loop() {
    int raw = analogRead(MQ2_PIN);

    Serial.print("Raw Gas ADC: ");
    Serial.println(raw);

    delay(30000);
}

