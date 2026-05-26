#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include "wifi_manager.h"
#include "../../include/config.h"

static bool wifiConnected = false;

void connectToWiFi() {
    Serial.print("📡 Connecting to WiFi");
    
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        wifiConnected = true;
        Serial.println("\n WiFi connected!");
        Serial.print("  IP address: ");
        Serial.println(WiFi.localIP());
        
        configTime(TIMEZONE_OFFSET, 0, NTP_SERVER);
        
        Serial.print(" Syncing time");
        int timeAttempts = 0;
        while (time(nullptr) < 100000 && timeAttempts < 20) {
            delay(500);
            Serial.print(".");
            timeAttempts++;
        }
        
        if (time(nullptr) > 100000) {
            Serial.println("\nTime synchronized!");
        } else {
            Serial.println("\nTime sync timeout!");
        }
    } else {
        wifiConnected = false;
        Serial.println("\nWiFi connection failed!");
    }
}

bool isWiFiConnected() {
    return wifiConnected && (WiFi.status() == WL_CONNECTED);
}

String getFormattedTime() {
    if (!isWiFiConnected()) return "--:--";
    
    time_t now = time(nullptr);
    struct tm *timeinfo = localtime(&now);
    
    char buffer[6];
    strftime(buffer, sizeof(buffer), "%H:%M", timeinfo);
    return String(buffer);
}

String getFormattedDate() {
    if (!isWiFiConnected()) return "--/--/--";
    
    time_t now = time(nullptr);
    struct tm *timeinfo = localtime(&now);
    
    char buffer[12];
    strftime(buffer, sizeof(buffer), "%d/%m/%y", timeinfo);
    return String(buffer);
}

int getCurrentHour() {
    if (!isWiFiConnected()) return 0;
    
    time_t now = time(nullptr);
    struct tm *timeinfo = localtime(&now);
    return timeinfo->tm_hour;
}

int getCurrentMinute() {
    if (!isWiFiConnected()) return 0;
    
    time_t now = time(nullptr);
    struct tm *timeinfo = localtime(&now);
    return timeinfo->tm_min;
}