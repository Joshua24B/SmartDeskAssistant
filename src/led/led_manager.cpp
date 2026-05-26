#include <Arduino.h>
#include "led_manager.h"
#include "../../include/config.h"

void initLEDs() {
    pinMode(LED_GREEN_PIN, OUTPUT);
    pinMode(LED_RED_PIN, OUTPUT);
    pinMode(LED_YELLOW_PIN, OUTPUT);
    ledAllOff();
    Serial.println("LEDs initialized (Green, Red, Yellow)");
}

void ledGreenOn() {
    digitalWrite(LED_GREEN_PIN, HIGH);
    digitalWrite(LED_RED_PIN, LOW);
    digitalWrite(LED_YELLOW_PIN, LOW);
}

void ledGreenOff() {
    digitalWrite(LED_GREEN_PIN, LOW);
}

void ledRedOn() {
    digitalWrite(LED_RED_PIN, HIGH);
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(LED_YELLOW_PIN, LOW);
}

void ledRedOff() {
    digitalWrite(LED_RED_PIN, LOW);
}

void ledYellowOn() {
    digitalWrite(LED_YELLOW_PIN, HIGH);
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(LED_RED_PIN, LOW);
}

void ledYellowOff() {
    digitalWrite(LED_YELLOW_PIN, LOW);
}

void ledAllOff() {
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(LED_RED_PIN, LOW);
    digitalWrite(LED_YELLOW_PIN, LOW);
}

void ledBlinkGreen(int times, int delayMs) {
    for (int i = 0; i < times; i++) {
        ledGreenOn();
        delay(delayMs);
        ledGreenOff();
        delay(delayMs);
    }
}

void ledBlinkRed(int times, int delayMs) {
    for (int i = 0; i < times; i++) {
        ledRedOn();
        delay(delayMs);
        ledRedOff();
        delay(delayMs);
    }
}

void ledBlinkYellow(int times, int delayMs) {
    for (int i = 0; i < times; i++) {
        ledYellowOn();
        delay(delayMs);
        ledYellowOff();
        delay(delayMs);
    }
}

void ledCelebration() {
    for (int i = 0; i < 3; i++) {
        ledGreenOn();
        delay(100);
        ledGreenOff();
        ledRedOn();
        delay(100);
        ledRedOff();
        ledYellowOn();
        delay(100);
        ledYellowOff();
    }
    ledRedOn();
}