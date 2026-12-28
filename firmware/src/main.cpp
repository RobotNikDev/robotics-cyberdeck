#include <Arduino.h>

constexpr unsigned long HEARTBEAT_INTERVAL_MS = 2000UL;

unsigned long lastHeartbeatMs = 0;

void setup() {
    Serial.begin(115200);
    Serial.println();
    Serial.println("Robotics Cyberdeck");
    Serial.println("Firmware initialized");
}

void loop() {
    unsigned long currentTimeMs = millis();
    if (currentTimeMs - lastHeartbeatMs >= HEARTBEAT_INTERVAL_MS){
        Serial.println("[SYSTEM] Heartbeat...");
        lastHeartbeatMs = currentTimeMs;
        Serial.print("[SYSTEM] Uptime: ");
        Serial.print(currentTimeMs);
        Serial.println(" ms");
    }
}