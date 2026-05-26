#include <Arduino.h>
#include "button_manager.h"
#include "../../include/config.h"

static unsigned long lastStartStopPress = 0;
static unsigned long lastPauseResumePress = 0;
static bool lastStartStopState = HIGH;
static bool lastPauseResumeState = HIGH;

void initButtons() {
    pinMode(START_STOP_PIN, INPUT_PULLUP);
    pinMode(PAUSE_RESUME_PIN, INPUT_PULLUP);
    Serial.println("Buttons initialized");
    Serial.print("Start/Stop on GPIO");
    Serial.println(START_STOP_PIN);
    Serial.print("Pause/Resume on GPIO");
    Serial.println(PAUSE_RESUME_PIN);
}

bool isStartStopPressed() {
    bool currentState = digitalRead(START_STOP_PIN);
    
    if (currentState == LOW && lastStartStopState == HIGH) {
        if (millis() - lastStartStopPress > 200) {
            lastStartStopPress = millis();
            lastStartStopState = currentState;
            return true;
        }
    }
    
    lastStartStopState = currentState;
    return false;
}

bool isPauseResumePressed() {
    bool currentState = digitalRead(PAUSE_RESUME_PIN);
    
    if (currentState == LOW && lastPauseResumeState == HIGH) {
        if (millis() - lastPauseResumePress > 200) {
            lastPauseResumePress = millis();
            lastPauseResumeState = currentState;
            return true;
        }
    }
    
    lastPauseResumeState = currentState;
    return false;
}