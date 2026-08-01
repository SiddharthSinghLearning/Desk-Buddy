#pragma once

#include <Arduino.h>
#include <WiFi.h>

class WiFiManager
{
public:

    WiFiManager();

    bool begin();

    void update();

    bool connect(
        const String& ssid,
        const String& password);

    bool isConnected() const;

    String getSSID() const;

private:

    String m_ssid;
    String m_password;

    bool m_connecting;

    unsigned long m_lastReconnectAttempt;

    static constexpr unsigned long
        RECONNECT_INTERVAL = 10000;
};