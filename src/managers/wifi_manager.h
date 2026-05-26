#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>

void connectToWiFi();
bool isWiFiConnected();
String getFormattedTime();
String getFormattedDate();
int getCurrentHour();
int getCurrentMinute();

#endif