// sensors/temperature.h
// Header file for DHT11 temperature and humidity sensor

#ifndef TEMPERATURE_H
#define TEMPERATURE_H

// ============================================
// PIN CONFIGURATION
// ============================================
#define DHTPIN 15          // DHT11 DATA pin connected to GPIO4
#define DHTTYPE DHT11     // Change to DHT22 if you have DHT22

// ============================================
// FUNCTION DECLARATIONS
// ============================================
void initTemperatureSensor();
float readTemperature();
float readHumidity();
void printTemperatureData();

#endif