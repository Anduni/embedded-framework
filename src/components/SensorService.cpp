#include "SensorService.h"

void SensorService::init () {
    if (!shtc3.begin()) {
        Logger::log(Loglevel::ERROR, m_componentName, "SHTC3 allocation or I2C init failed");
        return;
    }

    // subscribe to the timer event
    m_eventSystem->subscribe(AppEvent::TIMER_SENSOR_READ, [this](AppEvent e) { this->read(); });

    m_available = true;
    read();
}

void SensorService::read () {
    if (!m_available) return;

    
    sensors_event_t h, t;
    if (shtc3.getEvent(&h, &t)) {
        Logger::log(Loglevel::DEBUG, m_componentName, "read()");
        m_state->indoor.temperature = t.temperature;
        m_state->indoor.humidity = h.relative_humidity;
        m_eventSystem->publish(AppEvent::DATA_UPDATED);
    }
    else Logger::log(Loglevel::ERROR, m_componentName, "Sensor read failed");
}
