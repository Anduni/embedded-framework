#pragma once

struct WeatherData {
    float temperature = 0.0;
    int humidity = 0;
    int weathercode = 0;
};

struct IndoorData {
    float temperature = 0;
    int humidity = 0;
};

struct AppState {
    bool wifiConnected = false;
    char ip[16] = "0.0.0.0";
    WeatherData outdoor;
    IndoorData indoor;
};
