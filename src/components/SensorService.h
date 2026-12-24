#pragma once
#include <EventSystemUser.h>
#include <Adafruit_SHTC3.h>

// read data from SHTC3 sensor
class SensorService : public EventSystemUser {
public:
    using EventSystemUser::EventSystemUser;
    void init () override;
    void read ();
private:
    Adafruit_SHTC3 shtc3 = Adafruit_SHTC3();
    const char* m_componentName = "Sensor";
};
