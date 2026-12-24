#pragma once
#include <WiFi.h>
#include <EventSystemUser.h>

class WifiManager : public EventSystemUser {
public:
    using EventSystemUser::EventSystemUser;
    void init () override;
private:
    void onWifiEvent (WiFiEvent_t event, WiFiEventInfo_t info);
    const char* m_componentName = "Wifi";
};
