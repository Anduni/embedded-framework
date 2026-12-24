#pragma once
#include <HardwareSerial.h>

enum class Loglevel : uint8_t {
    NONE,
    ERROR,
    WARN,
    INFO,
    DEBUG
};

static const char* levelName (Loglevel level) {
    switch (level) {
        case Loglevel::ERROR: return "ERROR";
        case Loglevel::WARN: return "WARN";
        case Loglevel::INFO: return "INFO";
        case Loglevel::DEBUG: return "DEBUG";
        default: return "UNKNOWN";
    }
}


class Logger {
public:
    Logger() = delete;

    static void setLoglevel (Loglevel level) { m_loglevel = level; }

    static void log (Loglevel level, const char* source, const char* message, ...) {
        if (level > m_loglevel) return;

        char messageBuffer[128];
        va_list args;
        va_start(args, message);
        vsnprintf(messageBuffer, sizeof(messageBuffer), message, args);
        va_end(args);

        Serial.printf("[%8lu] [%s] [%s] %s\n", millis(), levelName(level), source, messageBuffer);
    }

private:
    inline static Loglevel m_loglevel = Loglevel::ERROR;
};
