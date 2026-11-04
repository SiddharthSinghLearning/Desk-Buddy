#pragma once

#include <Arduino.h>

#include "Connectivity/BLEManager.h"
#include "Connectivity/BLECommand.h"
#include "Connectivity/WiFiManager.h"
#include "Connectivity/TimeManager.h"
#include "Connectivity/WeatherManager.h"

#include "Core/DeskBuddyState.h"

#include "Notification/PhoneNotification.h"

class ConnectivityManager
{
public:

    ConnectivityManager();

    bool begin(
        const String& deviceName);

    void update();

    void updateState(
        const DeskBuddyState& state);

    bool hasPendingNotification() const;

    NotificationType getPendingNotification();

    bool isTimeValid() const;

    String getTimeString() const;

    String getDateString() const;

    const WeatherData&
    getWeather() const;

    bool fetchWeather();

private:

    BLEManager m_bleManager;

    WiFiManager m_wifiManager;

    TimeManager m_timeManager;

    WeatherManager m_weatherManager;

    void processCommand(
        const BLECommand& command);
};