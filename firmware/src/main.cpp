#include <Arduino.h>

constexpr unsigned long HEARTBEAT_INTERVAL_MS = 1000UL;
constexpr unsigned long SYSTEM_UPDATE_INTERVAL_MS = 2000UL;
constexpr unsigned long DIAGNOSTIC_INTERVAL_MS = 500UL;
constexpr unsigned long STATE_DURATION_MS = 4000UL;


unsigned long lastHeartbeatMs = 0;
unsigned long lastSystemUpdateMs = 0;
unsigned long lastSystemDiagnosticMs = 0;
unsigned long stateEnteredAtMs = 0;


enum class SystemState {
    Booting,
    Working,
    Error
};

SystemState currentState = SystemState::Booting;

bool isIntervalElapsed(const unsigned long currentTimeMs,
                       const unsigned long lastExecutionMs,
                       const unsigned long intervalMs
                       ) {
    return currentTimeMs - lastExecutionMs >= intervalMs;
}

const char* getSystemStateMessage(const SystemState state) {
    switch (state) {
        case SystemState::Booting: return "[SYSTEM] Booting";
        case SystemState::Working: return "[SYSTEM] Working";
        case SystemState::Error:   return "[SYSTEM] Error";
    }
    return "[SYSTEM] Unknown value ⚠️";
}

void transitionTo(const SystemState newState, const unsigned long nowMs) {
    if (currentState == newState) {
        return;
    }
    currentState = newState;
    stateEnteredAtMs = nowMs;
    Serial.println(getSystemStateMessage(currentState));
}

void systemHeartbeat(const unsigned long currentTimeMs) {
    if(isIntervalElapsed(currentTimeMs, lastHeartbeatMs, HEARTBEAT_INTERVAL_MS)) {
        lastHeartbeatMs = currentTimeMs;
        Serial.println("[SYSTEM] Heartbeat...");
    }
}

void systemUpdate(const unsigned long currentTimeMs) {
    if(isIntervalElapsed(currentTimeMs, lastSystemUpdateMs, SYSTEM_UPDATE_INTERVAL_MS)) {
        lastSystemUpdateMs = currentTimeMs;
        Serial.println("[SYSTEM] UPDATE...");
    }
}

void systemDiagnostic(const unsigned long currentTimeMs) {
    if(isIntervalElapsed(currentTimeMs, lastSystemDiagnosticMs, DIAGNOSTIC_INTERVAL_MS)) {
        lastSystemDiagnosticMs = currentTimeMs;
        Serial.println("[SYSTEM] DIAGNOSTIC...");
    }
}

void switchSystemState(const unsigned long currentTimeMs) {
        switch(currentState) {
            case SystemState::Booting:
                systemUpdate(currentTimeMs);
                if(isIntervalElapsed(currentTimeMs, stateEnteredAtMs, STATE_DURATION_MS)) {
                    transitionTo(SystemState::Working, currentTimeMs);
                }
                break;
            case SystemState::Working:
                systemHeartbeat(currentTimeMs);
                if(isIntervalElapsed(currentTimeMs, stateEnteredAtMs, STATE_DURATION_MS)) {
                    transitionTo(SystemState::Error, currentTimeMs);
                }
                break;
            case SystemState::Error:
                systemDiagnostic(currentTimeMs);
                if(isIntervalElapsed(currentTimeMs, stateEnteredAtMs, STATE_DURATION_MS)) {
                    transitionTo(SystemState::Booting, currentTimeMs);
                }
                break;
        }
}

void setup() {
    Serial.begin(115200);
    Serial.println();
    Serial.println("Robotics Cyberdeck");
    Serial.println("Firmware initialized");
    Serial.println(getSystemStateMessage(currentState));
    unsigned long currentTimeMs = millis();
    stateEnteredAtMs = currentTimeMs;
}

void loop() {
    unsigned long currentTimeMs = millis();
    switchSystemState(currentTimeMs);
}