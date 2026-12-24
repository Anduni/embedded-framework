#pragma once
#include <EventSystemUser.h>

// request weather data from open-meteo
class WeatherService : public EventSystemUser {
public:
    using EventSystemUser::EventSystemUser;
    void init () override;
private:
    void fetch ();
    const char* m_componentName = "Weather";
};
