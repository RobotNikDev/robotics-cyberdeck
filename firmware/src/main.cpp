#include <Arduino.h>

constexpr unsigned long HEARTBEAT_INTERVAL_MS = 2000UL;
constexpr unsigned long SYSTEM_UPDATE_INTERVAL_MS = 500UL;
constexpr unsigned long DIAGNOSTICS_INTERVAL_MS = 5000UL;

unsigned long lastHeartbeatMs = 0;
unsigned long lastSystemUpdateMs = 0;
unsigned long lastDiagnosticMs = 0;

void setup() {
    Serial.begin(115200);
    Serial.println();
    Serial.println("Robotics Cyberdeck");
    Serial.println("Firmware initialized");
}

void heartbeat(const unsigned long currentTimeMs) {
    if (currentTimeMs - lastHeartbeatMs >= HEARTBEAT_INTERVAL_MS){
        Serial.println("[SYSTEM] Heartbeat...");
        lastHeartbeatMs = currentTimeMs;
        Serial.print("[SYSTEM] Uptime: ");
        Serial.print(currentTimeMs);
        Serial.println(" ms");
    }
}

void systemUpdate(const unsigned long currentTimeMs) {
    if (currentTimeMs - lastSystemUpdateMs >= SYSTEM_UPDATE_INTERVAL_MS) {
        Serial.println("[SYSTEM] Update");
        lastSystemUpdateMs = currentTimeMs;
    }
}

void diagnostic(const unsigned long currentTimeMs) {
     if (currentTimeMs - lastDiagnosticMs >= DIAGNOSTICS_INTERVAL_MS) {
        Serial.println("[DIAGNOSTICS] Snapshot");
        lastDiagnosticMs = currentTimeMs;
    }
}


void loop() {
    unsigned long currentTimeMs = millis();
    heartbeat(currentTimeMs);
    systemUpdate(currentTimeMs);
    diagnostic(currentTimeMs);
}