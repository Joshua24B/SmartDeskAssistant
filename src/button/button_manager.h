#ifndef BUTTON_MANAGER_H
#define BUTTON_MANAGER_H

#include <Arduino.h>

void initButtons();
bool isStartStopPressed();
bool isPauseResumePressed();

#endif