#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include "tft_manager.h"
#include "../../include/config.h"

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

void initTFT() {
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);
    
    SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
    delay(100);
    
    tft.initR(INITR_BLACKTAB);
    delay(100);
    
    tft.setRotation(1);
    tft.fillScreen(ST77XX_BLACK);
    
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(20, 60);
    tft.println("Smart Desk");
    tft.setCursor(35, 80);
    tft.println("Assistant");
    
    Serial.println("TFT Display initialized (128x160)");
    delay(2000);
    clearTFT();
}

void clearTFT() {
    tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(0, 0);
}

void showWelcome(String name) {
    clearTFT();
    tft.setTextSize(2);
    tft.setTextColor(ST77XX_GREEN);
    tft.setCursor(20, 50);
    tft.println("Welcome");
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(15, 80);
    tft.println(name);
    delay(1500);
    clearTFT();
}

void showSchedule(String name, String events[6]) {
    clearTFT();
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_CYAN);
    tft.setCursor(0, 0);
    tft.print(name);
    tft.println("'s Schedule");
    
    tft.drawLine(0, 12, SCREEN_WIDTH, 12, ST77XX_WHITE);
    
    tft.setTextColor(ST77XX_WHITE);
    for (int i = 0; i < 6; i++) {
        tft.setCursor(2, 20 + (i * 22));
        String eventLine = events[i];
        if (eventLine.length() > 15) {
            eventLine = eventLine.substring(0, 14) + ".";
        }
        tft.println(eventLine);
    }
    
    tft.setCursor(10, SCREEN_HEIGHT - 10);
    tft.setTextColor(ST77XX_YELLOW);
    tft.println("Tap to continue");
}

void showCardAccepted() {
    clearTFT();
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_GREEN);
    tft.setCursor(35, 65);
    tft.println("OK!");
    delay(500);
}

void showUnknownCard() {
    clearTFT();
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_RED);
    tft.setCursor(15, 60);
    tft.println("Unknown Card!");
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(10, 85);
    tft.println("Not registered");
    delay(2000);
    showIdle();
}

void showIdle() {
    clearTFT();
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(15, 50);
    tft.println("Smart Desk");
    tft.setCursor(25, 70);
    tft.println("Assistant");
    tft.drawLine(40, 90, 88, 90, ST77XX_WHITE);
    tft.setTextColor(ST77XX_CYAN);
    tft.setCursor(18, 105);
    tft.println("Tap your card");
}

void showTimerScreen(int minutes, int seconds) {
    clearTFT();
    
    if (minutes < 0) minutes = 0;
    if (seconds < 0) seconds = 0;
    if (minutes > 99) minutes = 99;
    if (seconds > 59) seconds = 59;
    
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_CYAN);
    tft.setCursor(35, 10);
    tft.println("FOCUS MODE");
    tft.drawLine(0, 20, SCREEN_WIDTH, 20, ST77XX_WHITE);
    

    tft.setTextSize(3);
    tft.setTextColor(ST77XX_GREEN);
    tft.setCursor(25, 55);
    
    if (minutes < 10) tft.print("0");
    tft.print(minutes);
    tft.print(":");
    if (seconds < 10) tft.print("0");
    tft.print(seconds);
    
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(15, 120);
    tft.println("Button 1: Stop");
    tft.setCursor(10, 135);
    tft.println("Button 2: Pause");
    
}

void showTimerPaused(int minutes, int seconds) {
    clearTFT();
    
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(30, 10);
    tft.println("PAUSED");
    tft.drawLine(0, 20, SCREEN_WIDTH, 20, ST77XX_YELLOW);
    
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(25, 55);
    
    if (minutes < 10) tft.print("0");
    tft.print(minutes);
    tft.print(":");
    if (seconds < 10) tft.print("0");
    tft.print(seconds);
    
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(10, 120);
    tft.println("Button 2: Resume");
    tft.setCursor(15, 135);
    tft.println("Button 1: Stop");
}

void showTimerComplete() {
    clearTFT();
    
    tft.setTextSize(2);
    tft.setTextColor(ST77XX_GREEN);
    tft.setCursor(15, 50);
    tft.println("TIME'S UP!");
    
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(20, 90);
    tft.println("Great job!");
    tft.setCursor(10, 115);
    tft.println("Take a break!");
}

void showTimerStopped() {
    clearTFT();
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_RED);
    tft.setCursor(25, 70);
    tft.println("Timer Stopped");
    delay(1500);
    showIdle();
}

void showTimeScreen(String time, String date) {
    clearTFT();
    
    // Big time
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_CYAN);
    tft.setCursor(15, 40);
    tft.println(time);
    
    // Date below
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(20, 90);
    tft.println(date);
    
    // Instruction
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(10, 130);
    tft.println("Tap card for menu");

}

void updateTimeDisplay(String time, String date) {
    tft.fillRect(15, 40, 100, 30, ST77XX_BLACK);
    tft.fillRect(20, 90, 90, 15, ST77XX_BLACK);
    
    // time
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_CYAN);
    tft.setCursor(15, 40);
    tft.println(time);
    
    // date
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(20, 90);
    tft.println(date);
    
}