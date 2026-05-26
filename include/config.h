// include/config.h

#ifndef CONFIG_H
#define CONFIG_H

#define WIFI_SSID       "..........."     
#define WIFI_PASSWORD   "..........." 
#define NTP_SERVER      "pool.ntp.org"
#define TIMEZONE_OFFSET 18000   // Seconds from GMT

// RFID Module (RC522) - SPI Pins
#define RFID_SS_PIN     5
#define RFID_SCK_PIN    18
#define RFID_MOSI_PIN   23
#define RFID_MISO_PIN   19
#define RFID_RST_PIN    22

// TFT Display (ST7735) - Shared SPI

#define TFT_CS          15
#define TFT_RST         27
#define TFT_DC          4
#define TFT_MOSI        23
#define TFT_SCLK        18
#define TFT_BL          2

#define SCREEN_WIDTH    128
#define SCREEN_HEIGHT   160

// Focus Timer - Buttons & LEDs
#define START_STOP_PIN   33
#define PAUSE_RESUME_PIN 25

#define LED_GREEN_PIN    12
#define LED_RED_PIN      14
#define LED_YELLOW_PIN   13

#define FOCUS_DURATION_MS   30000  // 30 seconds

// System Settings
#define SCHEDULE_FILE       "/schedules.txt"

#endif