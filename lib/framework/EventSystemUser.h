#pragma once
#include <AppState.h>
#include <EventSystem.h>
#include <Logging.h>

class EventSystemUser
{
protected:
    AppState* m_state = nullptr;
    EventSystem* m_eventSystem = nullptr;
    bool m_available = false;
public:
    EventSystemUser(AppState& state, EventSystem& eventSystem) 
        : m_state(&state)
        , m_eventSystem(&eventSystem) {}
    virtual ~EventSystemUser() = default;
    virtual void init () {};
};
