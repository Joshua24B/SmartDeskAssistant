#ifndef LED_MANAGER_H
#define LED_MANAGER_H

#include <Arduino.h>

void initLEDs();
void ledGreenOn();
void ledGreenOff();
void ledRedOn();
void ledRedOff();
void ledYellowOn();
void ledYellowOff();
void ledAllOff();
void ledBlinkGreen(int times, int delayMs);
void ledBlinkRed(int times, int delayMs);
void ledBlinkYellow(int times, int delayMs);
void ledCelebration();

#endif