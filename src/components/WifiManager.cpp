#include "WifiManager.h"
#include "Config.h"

void WifiManager::init () {
    Serial.printf("connecting to %s\n", Config::WIFI_SSID);
    WiFi.setHostname(Config::WIFI_HOSTNAME);
    WiFi.begin(Config::WIFI_SSID, Config::WIFI_PW);
    WiFi.onEvent([this](WiFiEvent_t event, WiFiEventInfo_t info){
        this->onWifiEvent(event, info);
    });
}

void WifiManager::onWifiEvent (WiFiEvent_t event, WiFiEventInfo_t info) {
    Serial.println(WiFi.eventName(event));
    switch (event) {
        case ARDUINO_EVENT_WIFI_STA_GOT_IP:
            m_state->wifiConnected = true;
            m_state->ip = WiFi.localIP().toString();
            Serial.printf("ip: %s\n", m_state->ip.c_str());
            m_eventSystem->publish(AppEvent::WIFI_CONNECTED);
            break;
        default: break;
    }
} 
