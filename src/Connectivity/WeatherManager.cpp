#include "Connectivity/WeatherManager.h"

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#include "Secrets.h"

// --------------------------------------------------
// Constructor
// --------------------------------------------------

WeatherManager::WeatherManager()
{
}

// --------------------------------------------------
// Begin
// --------------------------------------------------

bool WeatherManager::begin()
{
    return true;
}

// --------------------------------------------------
// Background Update
// --------------------------------------------------

void WeatherManager::update()
{
    if (!WiFi.isConnected())
        return;

    unsigned long now = millis();

    if (m_lastFetch == 0 ||
        now - m_lastFetch >= FETCH_INTERVAL)
    {
        if (fetchWeather())
        {
            m_lastFetch = now;
        }
    }
}

// --------------------------------------------------
// Fetch Weather
// --------------------------------------------------

bool WeatherManager::fetchWeather()
{
    if (!WiFi.isConnected())
    {
        m_weather.valid = false;
        return false;
    }

    HTTPClient http;

    String url =
        "https://api.openweathermap.org/data/2.5/weather?q=" +
        String(WEATHER_CITY) +
        "&units=metric&appid=" +
        String(OPENWEATHER_API_KEY);

    http.begin(url);

    int httpCode = http.GET();

    if (httpCode != HTTP_CODE_OK)
    {
        http.end();

        m_weather.valid = false;

        return false;
    }

    String payload = http.getString();

    http.end();

    DynamicJsonDocument doc(2048);

    DeserializationError error =
        deserializeJson(doc, payload);

    if (error)
    {
        m_weather.valid = false;
        return false;
    }

    m_weather.temperature =
        round(doc["main"]["temp"].as<float>());

    m_weather.humidity =
        doc["main"]["humidity"].as<int>();

    m_weather.condition =
        doc["weather"][0]["main"].as<String>();

    m_weather.valid = true;

    return true;
}

// --------------------------------------------------
// Getter
// --------------------------------------------------

const WeatherData&
WeatherManager::getWeather() const
{
    return m_weather;
}