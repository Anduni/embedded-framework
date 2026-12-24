#pragma once
#include <Wire.h>
#include <Logging.h>

void RunDiagnostic () {
    for (size_t address = 1; address < 127; address++) {
        Wire.beginTransmission(address);
        if (Wire.endTransmission() == 0) {
            Logger::log(Loglevel::DEBUG, "Diagnostic", "I2C device at 0x%02X", address);
        }
    }
}
