#include <Arduino.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <EventSystem.h>

#include "Config.h"
#include "AppState.h"
#include "Diagnostic.h"

#include "components/WifiManager.h"
#include "components/DisplayManager.h"
#include "components/SensorService.h"
#include "components/WeatherService.h"

// setup state and eventsystem
AppState state;
EventSystem eventSystem;

// setup components
WifiManager wifiManager(state, eventSystem);
DisplayManager display(state, eventSystem);
SensorService sensor(state, eventSystem);
WeatherService weather(state, eventSystem);

void setup () {
    Serial.begin(115200);
    delay(100);
    Serial.printf("%s booted\n", Config::WIFI_HOSTNAME);
    RunDiagnostic();

    wifiManager.init();
    display.init();
    sensor.init();
    weather.init();
}

void updateTimerSensorRead () {
    static unsigned long last = 0;
    if (millis() - last >= 5000ul) {
        last += 5000ul;
        eventSystem.publish(AppEvent::TIMER_SENSOR_READ);
    }
}

void loop () {
    updateTimerSensorRead();
    eventSystem.dispatch();
    delay(16); // roughly 60 updates per second
}
