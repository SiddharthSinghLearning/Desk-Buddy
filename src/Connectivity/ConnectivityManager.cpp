#include "Connectivity/ConnectivityManager.h"

// --------------------------------------------------
// Constructor
// --------------------------------------------------

ConnectivityManager::ConnectivityManager()
{
}

// --------------------------------------------------
// Begin
// --------------------------------------------------

bool ConnectivityManager::begin(
    const String& deviceName)
{
    m_wifiManager.begin();

    m_timeManager.begin();

    m_weatherManager.begin();

    return m_bleManager.begin(
        deviceName);
}

// --------------------------------------------------
// Update
// --------------------------------------------------

void ConnectivityManager::update()
{
    m_bleManager.update();

    if (m_wifiManager.isConnected())
    {
        m_timeManager.update();

        m_weatherManager.update();
    }

    // ----------------------------------
    // BLE Command Routing
    // ----------------------------------

    if (m_bleManager.hasPendingCommand())
    {
        BLECommand command =
            m_bleManager.getPendingCommand();

        processCommand(
            command);
    }

    m_wifiManager.update();
}

// --------------------------------------------------
// State Updates
// --------------------------------------------------

void ConnectivityManager::updateState(
    const DeskBuddyState& state)
{
    m_bleManager.updateState(
        state);
}

// --------------------------------------------------
// Notification Bridge
// --------------------------------------------------

bool ConnectivityManager::
hasPendingNotification() const
{
    return m_bleManager
        .hasPendingNotification();
}

NotificationType
ConnectivityManager::
getPendingNotification()
{
    return m_bleManager
        .getPendingNotification();
}

// --------------------------------------------------
// Command Processing
// --------------------------------------------------

void ConnectivityManager::processCommand(
    const BLECommand& command)
{
    switch (command.type)
    {
    case BLECommandType::WIFI_CONFIG:

        Serial.println();
        Serial.println(
            "Processing WiFi Command");

        Serial.print(
            "SSID: ");

        Serial.println(
            command.ssid);

        m_wifiManager.connect(
            command.ssid,
            command.password);

        break;

    default:
        break;
    }
}

// --------------------------------------------------
// Time Access
// --------------------------------------------------

bool ConnectivityManager::
isTimeValid() const
{
    return m_timeManager
        .isTimeValid();
}

String ConnectivityManager::
getTimeString() const
{
    return m_timeManager
        .getTimeString();
}

String ConnectivityManager::
getDateString() const
{
    return m_timeManager
        .getDateString();
}

// --------------------------------------------------
// Weather Access
// --------------------------------------------------

const WeatherData&
ConnectivityManager::
getWeather() const
{
    return m_weatherManager
        .getWeather();
}

bool ConnectivityManager::fetchWeather()
{
    return m_weatherManager.fetchWeather();
}