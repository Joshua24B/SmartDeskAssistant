#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include "rfid_manager.h"
#include "../../include/config.h"

MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);

void initRFID() {
    SPI.begin(RFID_SCK_PIN, RFID_MISO_PIN, RFID_MOSI_PIN, RFID_SS_PIN);
    rfid.PCD_Init();
    
    byte version = rfid.PCD_ReadRegister(MFRC522::VersionReg);
    Serial.print("RFID Version: 0x");
    Serial.println(version, HEX);
    
    if (version == 0x00 || version == 0xFF) {
        Serial.println("RFID reader not responding! Check wiring.");
    } else {
        Serial.println("RFID reader initialized");
    }
}

bool isCardPresent() {
    return rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial();
}

String readCardUID() {
    String uid = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
        uid += String(rfid.uid.uidByte[i] < 0x10 ? "0" : "");
        uid += String(rfid.uid.uidByte[i], HEX);
        uid.toUpperCase();
        if (i < rfid.uid.size - 1) uid += ":";
    }
    rfid.PICC_HaltA();
    return uid;
}