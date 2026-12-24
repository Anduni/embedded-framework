#pragma once
#include <functional>
#include <vector>
#include <Logging.h>

enum class AppEvent {
    WIFI_CONNECTED,
    WIFI_DISCONNECTED,
    DATA_UPDATED,
    TIMER_SENSOR_READ,
    TIMER_WEATHER_FETCH
};

static const char* eventName(AppEvent event) {
    switch (event) {
        case AppEvent::WIFI_CONNECTED: return "WIFI_CONNECTED";
        case AppEvent::WIFI_DISCONNECTED: return "WIFI_DISCONNECTED";
        case AppEvent::DATA_UPDATED: return "DATA_UPDATED";
        case AppEvent::TIMER_SENSOR_READ: return "TIMER_SENSOR_READ";
        case AppEvent::TIMER_WEATHER_FETCH: return "TIMER_WEATHER_FETCH";
        default: return "UNKNOWN";
    }
}


class EventSystem {
public:
    using Handler = std::function<void(AppEvent)>;

    void subscribe (AppEvent event, Handler handler) {
        if (m_listenerCount < MAX_EVENT_LISTENERS)
            m_listeners[m_listenerCount++] = {event, handler};
    }

    void publish (AppEvent event) {
        size_t _queueHead = (m_queueHead + 1) % MAX_EVENT_QUEUE;
        if (_queueHead == m_queueTail) {
            Logger::log(Loglevel::WARN, m_componentName, "Dropped event %s", eventName(event));
            return;
        }
        m_queue[_queueHead] = event;
        m_queueHead = _queueHead;
        Logger::log(Loglevel::INFO, m_componentName, "Publish event %s at %d", eventName(event), _queueHead);
    }

    void dispatch () {
        Logger::log(Loglevel::DEBUG, m_componentName, "Eventqueue tail at %d, head at %d", m_queueTail, m_queueHead);
        while (true) {
            if (m_queueHead == m_queueTail) { break; }
            AppEvent currentEvent;
            m_queueTail = (m_queueTail + 1) % MAX_EVENT_QUEUE;
            currentEvent = m_queue[m_queueTail];
            for (size_t i = 0; i < m_listenerCount; i++) {
                if (m_listeners[i].event == currentEvent) {
                    m_listeners[i].handler(currentEvent);
                }
            }
        }
    }

private:
    static constexpr size_t MAX_EVENT_LISTENERS = 16;
    static constexpr size_t MAX_EVENT_QUEUE = 16;
    struct Listener { AppEvent event; Handler handler; };
    Listener m_listeners[MAX_EVENT_LISTENERS];
    AppEvent m_queue[MAX_EVENT_QUEUE];
    size_t m_listenerCount = 0;
    size_t m_queueHead = 0;
    size_t m_queueTail = 0;
    const char* m_componentName = "Eventsystem";
};
