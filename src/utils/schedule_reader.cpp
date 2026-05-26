// src/utils/schedule_reader.cpp

#include <Arduino.h>
#include <LittleFS.h>
#include "schedule_reader.h"
#include "../../include/config.h"

bool initScheduleFile() {
    if (!LittleFS.begin()) {
        Serial.println("LittleFS mount failed!");
        return false;
    }
    Serial.println("✅ File system ready!");
    
    if (!LittleFS.exists(SCHEDULE_FILE)) {
        Serial.println("Schedule file not found!");
        return false;
    }
    
    Serial.println("Schedule file loaded!");
    return true;
}

UserSchedule findUserByUID(String uid) {
    UserSchedule result;
    result.valid = false;
    
    File file = LittleFS.open(SCHEDULE_FILE, "r");
    if (!file) {
        Serial.println("Cannot open schedule file!");
        return result;
    }
    
    while (file.available()) {
        String line = file.readStringUntil('\n');
        line.trim();
        
        if (line.length() == 0) continue;
        
        if (line.startsWith(uid)) {
            int comma1 = line.indexOf(',');
            int comma2 = line.indexOf(',', comma1 + 1);
            
            result.uid = line.substring(0, comma1);
            result.name = line.substring(comma1 + 1, comma2);
            
            int pos = comma2 + 1;
            for (int i = 0; i < 6; i++) {
                int nextComma = line.indexOf(',', pos);
                if (nextComma == -1) nextComma = line.length();
                result.events[i] = line.substring(pos, nextComma);
                pos = nextComma + 1;
            }
            
            result.valid = true;
            break;
        }
    }
    
    file.close();
    return result;
}