#ifndef RFID_READER_H
#define RFID_READER_H

#include <SPI.h>
#include <MFRC522.h>
#include "Config.h"

class RfidReader {
public:
    RfidReader() : mfrc522(PIN_RFID_SDA, PIN_RFID_RST) {}

    void setup() {
        SPI.begin();
        mfrc522.PCD_Init();
    }

    String checkForCard() {
        // Reset the loop if no new card present on the sensor/reader. This saves the entire process when idle.
        if (!mfrc522.PICC_IsNewCardPresent()) {
            return "";
        }

        // Select one of the cards
        if (!mfrc522.PICC_ReadCardSerial()) {
            return "";
        }

        String uid = "";
        for (byte i = 0; i < mfrc522.uid.size; i++) {
            uid += String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
            uid += String(mfrc522.uid.uidByte[i], HEX);
        }
        uid.toUpperCase();
        
        // Halt PICC to stop reading the same card
        mfrc522.PICC_HaltA();
        mfrc522.PCD_StopCrypto1();
        
        return uid;
    }

private:
    MFRC522 mfrc522;
};

#endif
