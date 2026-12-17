#include "WeatherService.h"
#include "Config.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>

void WeatherService::init () {
    // this is because the eventsystem gives the event as argument and fetch() takes no arguments
    // this is an extra object because it listens to multiple events
    auto triggerFetch = [this] (AppEvent e) {
        this->fetch();
    };
    m_eventSystem->subscribe(AppEvent::WIFI_CONNECTED, triggerFetch);
    m_eventSystem->subscribe(AppEvent::TIMER_SENSOR_READ, triggerFetch);
}

void WeatherService::fetch () {
    if (!m_state->wifiConnected) {
        Serial.printf("[Weather] ERROR: No wifi connection\n");
        return;
    }

    // get weather from open-meteo
    HTTPClient http;
    http.begin(Config::WEATHER_URL);
    int httpCode = http.GET();
    if (httpCode == HTTP_CODE_OK) {
        JsonDocument data;
        DeserializationError error = deserializeJson(data, http.getString());
        if (!error) {
            // read data into appstate outdoor struct
            m_state->outdoor.temperature = data["current"]["temperature_2m"];
            m_state->outdoor.humidity = data["current"]["relative_humidity_2m"];
            m_state->outdoor.weathercode = data["current"]["weather_code"];
            Serial.printf("[Weather] temp:%0.1fC\nhum:%d%%\nwc:%d\n", 
                m_state->outdoor.temperature, m_state->outdoor.humidity, m_state->outdoor.weathercode);
            m_eventSystem->publish(AppEvent::DATA_UPDATED);
        }
        else Serial.printf("[Weather] ERROR: Json parse failed. %s\n", error.c_str());
    }
    else Serial.printf("[Weather] ERROR: HTTP request failed. Code %d: %s\n", 
        httpCode, http.errorToString(httpCode).c_str());
}
