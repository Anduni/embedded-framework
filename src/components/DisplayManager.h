#pragma once
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <EventSystemUser.h>

class DisplayManager : public EventSystemUser {
public:
    using EventSystemUser::EventSystemUser;
    void init () override;
    void render ();
private:
    Adafruit_SH1106G display = Adafruit_SH1106G(128, 64, &Wire, -1);
    const char* m_componentName = "Display";
};
