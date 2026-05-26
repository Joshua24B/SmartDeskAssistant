#include <Arduino.h>
#include <LittleFS.h>
#include "config.h"
#include "rfid/rfid_manager.h"
#include "utils/schedule_reader.h"
#include "display/tft_manager.h"
#include "button/button_manager.h"
#include "led/led_manager.h"
#include "managers/wifi_manager.h"

enum TimerState {
    TIMER_IDLE,
    TIMER_RUNNING,
    TIMER_PAUSED,
    TIMER_COMPLETE
};

TimerState timerState = TIMER_IDLE;

unsigned long timerStartTime = 0;
unsigned long pausedRemaining = FOCUS_DURATION_MS;
unsigned long pauseStartTime = 0;


String currentUser = "";
String currentSchedule[6];
String lastScannedUID = "";
unsigned long lastCardReadTime = 0;

unsigned long lastTimeUpdate = 0;

void startTimer() {
    timerState = TIMER_RUNNING;
    timerStartTime = millis();
    ledAllOff();
    ledGreenOn();
    
    Serial.println("FOCUS TIMER STARTED!");
    Serial.print("   Duration: ");
    Serial.print(FOCUS_DURATION_MS / 60000);
    Serial.println(" minutes");
    Serial.println("   LED: GREEN");
    
    int minutes = pausedRemaining / 60000;
    int seconds = (pausedRemaining % 60000) / 1000;
    showTimerScreen(minutes, seconds);
}

void pauseTimer() {
    if (timerState == TIMER_RUNNING) {
        timerState = TIMER_PAUSED;
        pauseStartTime = millis();
        ledYellowOn();
        
        unsigned long elapsed = millis() - timerStartTime;
        pausedRemaining = FOCUS_DURATION_MS - elapsed;
        
        Serial.println("TIMER PAUSED");
        Serial.println("LED: YELLOW");
        
        int minutes = pausedRemaining / 60000;
        int seconds = (pausedRemaining % 60000) / 1000;
        showTimerPaused(minutes, seconds);
    }
}

void resumeTimer() {
    if (timerState == TIMER_PAUSED) {
        timerState = TIMER_RUNNING;
        unsigned long pausedDuration = millis() - pauseStartTime;
        timerStartTime += pausedDuration;
        ledGreenOn();
        
        Serial.println("TIMER RESUMED");
        Serial.println("LED: GREEN");
        
        int minutes = pausedRemaining / 60000;
        int seconds = (pausedRemaining % 60000) / 1000;
        showTimerScreen(minutes, seconds);
    }
}

void stopTimer() {
    timerState = TIMER_IDLE;
    pausedRemaining = FOCUS_DURATION_MS;
    ledAllOff();
    
    Serial.println("FOCUS TIMER STOPPED");

    
    showTimerStopped();
    showTimeScreen(getFormattedTime(), getFormattedDate());
}

void updateTimer() {
    if (timerState != TIMER_RUNNING) return;
    
    unsigned long elapsed = millis() - timerStartTime;
    
    if (elapsed > FOCUS_DURATION_MS) {
        elapsed = FOCUS_DURATION_MS;  // Cap at maximum
    }
    
    long remaining = (long)FOCUS_DURATION_MS - (long)elapsed;
    
    if (remaining < 0) {
        remaining = 0;
    }
    
    if (remaining <= 0) {
        timerState = TIMER_COMPLETE;
        pausedRemaining = FOCUS_DURATION_MS;
        ledCelebration();
        
        Serial.println("FOCUS TIMER COMPLETE!");
        Serial.println(" Completed! Take a break.");
  
        showTimerComplete();
        
        delay(5000);
        timerState = TIMER_IDLE;
        ledAllOff();
        showTimeScreen(getFormattedTime(), getFormattedDate());
    } else {
        static unsigned long lastDisplay = 0;
        if (millis() - lastDisplay > 1000) {
            lastDisplay = millis();
            
            int minutes = (int)(remaining / 60000);
            int seconds = (int)((remaining % 60000) / 1000);
            
            if (minutes < 0) minutes = 0;
            if (seconds < 0) seconds = 0;
            if (minutes > 99) minutes = 99;
            
            showTimerScreen(minutes, seconds);
            
            if (minutes < 60) { 
                Serial.print("Focus timer: ");
                Serial.print(minutes);
                Serial.print(":");
                if (seconds < 10) Serial.print("0");
                Serial.println(seconds);
            }
        }
    }
}

void processRFIDCard() {
    String uid = readCardUID();
    
    if (uid == lastScannedUID && millis() - lastCardReadTime < 2000) {
        return;
    }
    
    lastScannedUID = uid;
    lastCardReadTime = millis();
    
    Serial.print("Card UID: ");
    Serial.println(uid);
    
    showCardAccepted();
    
    UserSchedule user = findUserByUID(uid);
    
    if (user.valid) {
        Serial.print("Welcome, ");
        Serial.println(user.name);
        showWelcome(user.name);
        delay(800);
        showSchedule(user.name, user.events);
        delay(3000);
        showTimeScreen(getFormattedTime(), getFormattedDate());
    } else {
        Serial.println(" Unknown card!");
        showUnknownCard();

    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("SMART DESK ASSISTANT");
    Serial.println("with WiFi Time");

    
    initLEDs();
    
    initButtons();
    
    initTFT();
    
    connectToWiFi();
    
    if (isWiFiConnected()) {
        showTimeScreen(getFormattedTime(), getFormattedDate());
    } else {
        showIdle();
    }
    
    if (!initScheduleFile()) {
        Serial.println("Please upload schedules.txt!");
    }
    
    initRFID();
    
    Serial.println("\n System ready!");
    Serial.println("Tap your RFID card to see your schedule.");
    Serial.println("GPIO33: Start/Stop timer");
    Serial.println("GPIO25: Pause/Resume timer\n");
}

void loop() {

    updateTimer();
    if (timerState == TIMER_IDLE && isWiFiConnected()) {
        if (millis() - lastTimeUpdate > 60000) {
            lastTimeUpdate = millis();
            showTimeScreen(getFormattedTime(), getFormattedDate());
        }
    }
    
    if (isStartStopPressed()) {
        if (timerState == TIMER_RUNNING || timerState == TIMER_PAUSED) {
            stopTimer();
        } else if (timerState == TIMER_IDLE) {
            startTimer();
        }
    }
    
    if (isPauseResumePressed()) {
        if (timerState == TIMER_RUNNING) {
            pauseTimer();
        } else if (timerState == TIMER_PAUSED) {
            resumeTimer();
        }
    }
    
    if (timerState == TIMER_IDLE && isCardPresent()) {
        processRFIDCard();
        delay(500);
    }
    
    delay(100);
}