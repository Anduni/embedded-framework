#include "SensorService.h"

void SensorService::init () {

    if (!shtc3.begin()) {
        Serial.println("[Sensor] ERROR: SHTC3 allocation or I2C init failed");
        return;
    }

    // subscribe to the timer event
    m_eventSystem->subscribe(AppEvent::TIMER_SENSOR_READ, [this](AppEvent e) {
        this->read();
    });

    m_available = true;
    read();
}

void SensorService::read () {
    if (!m_available) return;

    sensors_event_t h, t;
    if (shtc3.getEvent(&h, &t)) {
        m_state->indoor.temperature = t.temperature;
        m_state->indoor.humidity = h.relative_humidity;
        m_eventSystem->publish(AppEvent::DATA_UPDATED);
    }
    else Serial.printf("[Sensor] ERROR: sensor read failed");
}
