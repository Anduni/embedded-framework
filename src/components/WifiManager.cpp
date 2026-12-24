#include "WifiManager.h"
#include "Config.h"

void WifiManager::init () {
    Logger::log(Loglevel::INFO, m_componentName, "Connecting to %s", Config::WIFI_SSID);
    WiFi.setHostname(Config::WIFI_HOSTNAME);
    WiFi.begin(Config::WIFI_SSID, Config::WIFI_PW);
    WiFi.onEvent([this](WiFiEvent_t event, WiFiEventInfo_t info){
        this->onWifiEvent(event, info);
    });
}

void WifiManager::onWifiEvent (WiFiEvent_t event, WiFiEventInfo_t info) {
    Logger::log(Loglevel::INFO, m_componentName, WiFi.eventName(event));
    switch (event) {
        case ARDUINO_EVENT_WIFI_STA_GOT_IP:
            m_state->wifiConnected = true;
            WiFi.localIP().toString().toCharArray(m_state->ip, sizeof(m_state->ip));
            Logger::log(Loglevel::INFO, m_componentName, "IP: %s", m_state->ip);
            m_eventSystem->publish(AppEvent::WIFI_CONNECTED);
            break;
        default: break;
    }
}
