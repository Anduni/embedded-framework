#pragma once
#include <Arduino.h>
#include <Wire.h>

void RunDiagnostic () {
    for (byte address = 1; address < 127; address++) {
        Wire.beginTransmission(address);
        if (Wire.endTransmission() == 0) {
            Serial.printf("[Diagnostic] I2C device at 0x%02X\n", address);
        }
    }
}
