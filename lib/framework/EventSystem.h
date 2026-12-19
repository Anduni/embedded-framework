#pragma once
#include <functional>
#include <vector>
#include <atomic>
#include <string_view>

enum class AppEvent {
    WIFI_CONNECTED,
    WIFI_DISCONNECTED,
    DATA_UPDATED,
    TIMER_SENSOR_READ,
    TIMER_WEATHER_FETCH
};

static String getEventName(AppEvent event) {
    switch (event) {
        case AppEvent::WIFI_CONNECTED: return "WIFI_CONNECTED";
        case AppEvent::WIFI_DISCONNECTED: return "WIFI_DISCONNECTED";
        case AppEvent::DATA_UPDATED: return "DATA_UPDATED";
        case AppEvent::TIMER_SENSOR_READ: return "TIMER_SENSOR_READ";
        case AppEvent::TIMER_WEATHER_FETCH: return "TIMER_WEATHER_FETCH";
    }
    return "UNKNOWN";
}


class EventSystem {
public:
    using Handler = std::function<void(AppEvent)>;

    void subscribe (AppEvent event, Handler handler) {
        m_listeners.push_back({event, handler});
    }

    void publish (AppEvent event) {
        if (m_queueCount < MAX_EVENT_QUEUE) {
            m_queue[m_queueCount++] = event;
            Serial.printf("[EventSystem] Event %s\n", getEventName(event).c_str());
        }
    }

    void dispatch () {
        while (m_queueCount > 0) {
            AppEvent currentEvent = m_queue[0];
            for (size_t i = 1; 1 < m_queueCount; ++i) {
                m_queue[i-1] = m_queue[i];
            }
            m_queueCount--;

            for (auto& listener: m_listeners) {
                if (listener.event == currentEvent) {
                    listener.handler(currentEvent);
                }
            }
        }
    }

private:
    struct Listener {
        AppEvent event;
        Handler handler;
    };
    static constexpr size_t MAX_EVENT_QUEUE = 16;
    AppEvent m_queue[MAX_EVENT_QUEUE];
    std::atomic<size_t> m_queueCount = 0;
    std::vector<Listener> m_listeners;
};
