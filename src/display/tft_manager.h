#ifndef TFT_MANAGER_H
#define TFT_MANAGER_H

#include <Arduino.h>

void initTFT();
void clearTFT();
void showWelcome(String name);
void showSchedule(String name, String events[6]);
void showCardAccepted();
void showUnknownCard();
void showIdle();
void showTimerScreen(int minutes, int seconds);
void showTimerPaused(int minutes, int seconds);
void showTimerComplete();
void showTimerStopped();
void showTimeScreen(String time, String date);
void updateTimeDisplay(String time, String date);

#endif