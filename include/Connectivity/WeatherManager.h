#pragma once

#include <Arduino.h>

struct WeatherData
{
    int temperature = 0;
    int humidity = 0;
    String condition = "";
    bool valid = false;
};

class WeatherManager
{
public:
    WeatherManager();

    bool begin();

    void update();

    bool fetchWeather();

    const WeatherData& getWeather() const;

private:
    WeatherData m_weather;

    unsigned long m_lastFetch = 0;

    static constexpr unsigned long FETCH_INTERVAL =
        10UL * 60UL * 1000UL;   // 10 minutes
};