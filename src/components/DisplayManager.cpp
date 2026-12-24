#include "DisplayManager.h"

void DisplayManager::init () {
    // this is because the eventsystem gives the event as argument and render() takes no arguments
    // this is an extra object because it listens to multiple events
    auto triggerRenderUpdate = [this] (AppEvent event) {
        this->render();
    };
    m_eventSystem->subscribe(AppEvent::WIFI_CONNECTED, triggerRenderUpdate);
    m_eventSystem->subscribe(AppEvent::DATA_UPDATED, triggerRenderUpdate);

    
    if (!display.begin(0x3C, true)) {
        Logger::log(Loglevel::ERROR, m_componentName, "SH1106 allocation or I2C init failed");
        return; // prevents storeProhibited crash
    }
    m_available = true;

    display.clearDisplay();
    display.setTextColor(SH110X_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("initializing...");
    display.display();
}

void DisplayManager::render () {    
    if (!m_available) return;

    display.clearDisplay();
    display.setCursor(0, 0);
    
    // display output
    display.printf("wifi:%s\n\n", m_state->wifiConnected ? m_state->ip : "not connected");
    display.printf("temp:%0.1fC\nhum:%d%%\n\n", m_state->indoor.temperature, m_state->indoor.humidity);
    display.printf("temp:%0.1fC\nhum:%d%%\nwc:%d\n", m_state->outdoor.temperature, m_state->outdoor.humidity, m_state->outdoor.weathercode);
    
    display.display();
}
