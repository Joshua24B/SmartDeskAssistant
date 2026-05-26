// sensors/temperature.cpp
// Implementation of DHT11 temperature and humidity sensor

#include <Arduino.h>
#include <DHT.h>
#include "temperature.h"

// Create DHT object
DHT dht(DHTPIN, DHTTYPE);

// ============================================
// INITIALIZE SENSOR
// Call this once in setup()
// ============================================
void initTemperatureSensor() {
    dht.begin();
    delay(2000);  // Wait for sensor to stabilize
    Serial.println("✅ Temperature sensor initialized on pin " + String(DHTPIN));
}

// ============================================
// READ TEMPERATURE
// Returns temperature in Celsius
// Returns -999.0 if read fails
// ============================================
float readTemperature() {
    float temp = dht.readTemperature();
    
    if (isnan(temp)) {
        Serial.println("⚠️ Failed to read temperature!");
        return -999.0;
    }
    
    return temp;
}

// ============================================
// READ HUMIDITY
// Returns humidity in percentage
// Returns -999.0 if read fails
// ============================================
float readHumidity() {
    float humidity = dht.readHumidity();
    
    if (isnan(humidity)) {
        Serial.println("⚠️ Failed to read humidity!");
        return -999.0;
    }
    
    return humidity;
}

// ============================================
// PRINT BOTH READINGS TO SERIAL MONITOR
// ============================================
void printTemperatureData() {
    float temp = readTemperature();
    float humidity = readHumidity();
    
    // Only print if both readings are valid
    if (temp != -999.0 && humidity != -999.0) {
        Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        Serial.print("🌡️ Temperature: ");
        Serial.print(temp);
        Serial.println(" °C");
        
        Serial.print("💧 Humidity: ");
        Serial.print(humidity);
        Serial.println(" %");
        
        // Comfort level analysis
        Serial.print("✨ Comfort: ");
        
        if (temp > 26) {
            Serial.print("Warm");
        } else if (temp < 20) {
            Serial.print("Cool");
        } else {
            Serial.print("Perfect temperature");
        }
        
        if (humidity > 70) {
            Serial.println(" - Humid");
        } else if (humidity < 30) {
            Serial.println(" - Dry");
        } else {
            Serial.println(" - Comfortable");
        }
    } else {
        Serial.println("⚠️ Waiting for sensor to stabilize...");
    }
}