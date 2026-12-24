#include <HardwareSerial.h>
#include <Ticker.h>

#include <EventSystem.h>
#include <AppState.h>
#include <Logging.h>

#include "Config.h"
#include "Diagnostic.h"

#include "components/WifiManager.h"
#include "components/DisplayManager.h"
#include "components/SensorService.h"
#include "components/WeatherService.h"

// setup state and eventsystem
AppState state;
EventSystem eventSystem;
Ticker ticker;

// setup components
WifiManager wifiManager(state, eventSystem);
DisplayManager display(state, eventSystem);
SensorService sensor(state, eventSystem);
WeatherService weather(state, eventSystem);

void setup () {
    Serial.begin(115200);
    delay(100);
    Logger::setLoglevel(Loglevel::INFO);
    Logger::log(Loglevel::INFO, "LIFECYCLE", "%s booted", Config::WIFI_HOSTNAME);
    RunDiagnostic();

    wifiManager.init();
    display.init();
    sensor.init();
    weather.init();

    ticker.attach(10.0f, []() { eventSystem.publish(AppEvent::TIMER_SENSOR_READ); });
}

void loop () {
    eventSystem.dispatch();
    delay(33); // roughly 30 updates per second
}
