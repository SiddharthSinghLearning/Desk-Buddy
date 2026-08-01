#include "Connectivity/WiFiManager.h"

// --------------------------------------------------
// Constructor
// --------------------------------------------------

WiFiManager::WiFiManager()
    : m_connecting(false),
      m_lastReconnectAttempt(0)
{
}

// --------------------------------------------------
// Begin
// --------------------------------------------------

bool WiFiManager::begin()
{
    WiFi.mode(WIFI_STA);

    WiFi.setAutoReconnect(true);
    WiFi.persistent(false);

    return true;
}

// --------------------------------------------------
// Connect
// --------------------------------------------------

bool WiFiManager::connect(
    const String& ssid,
    const String& password)
{
    m_ssid = ssid;
    m_password = password;

    Serial.println();
    Serial.println(
        "Starting WiFi Connection");

    Serial.print("SSID: ");
    Serial.println(m_ssid);

    // ----------------------------------
    // Clean Previous State
    // ----------------------------------

    WiFi.disconnect(true, true);

    delay(500);

    WiFi.mode(WIFI_STA);

    // ----------------------------------
    // Scan Networks
    // ----------------------------------

    Serial.println();
    Serial.println(
        "===== WIFI SCAN =====");

    int networks =
        WiFi.scanNetworks();

    Serial.print("Found ");
    Serial.print(networks);
    Serial.println(" networks");

    for (int i = 0; i < networks; i++)
    {
        Serial.print(i);
        Serial.print(" : ");
        Serial.print(
            WiFi.SSID(i));

        Serial.print("  RSSI=");
        Serial.println(
            WiFi.RSSI(i));
    }

    Serial.println(
        "=====================");

    WiFi.scanDelete();

    delay(200);

    // ----------------------------------
    // Begin Connection
    // ----------------------------------

    WiFi.begin(
        m_ssid.c_str(),
        m_password.c_str());

    Serial.print(
        "Initial WiFi Status: ");

    Serial.println(
        (int)WiFi.status());

    m_connecting = true;

    m_lastReconnectAttempt =
        millis();

    return true;
}

// --------------------------------------------------
// Update
// --------------------------------------------------

void WiFiManager::update()
{
    static wl_status_t lastStatus =
        (wl_status_t)-1;

    wl_status_t currentStatus =
        WiFi.status();

    if (currentStatus != lastStatus)
    {
        lastStatus =
            currentStatus;

        Serial.print(
            "WiFi Status = ");

        Serial.println(
            (int)currentStatus);
    }

    // ----------------------------------
    // Connected
    // ----------------------------------

    if (currentStatus ==
        WL_CONNECTED)
    {
        if (m_connecting)
        {
            m_connecting = false;

            Serial.println();
            Serial.println(
                "WiFi Connected");

            Serial.print(
                "IP Address: ");

            Serial.println(
                WiFi.localIP());

            Serial.print(
                "Gateway: ");

            Serial.println(
                WiFi.gatewayIP());

            Serial.print(
                "RSSI: ");

            Serial.println(
                WiFi.RSSI());
        }

        return;
    }

    // ----------------------------------
    // No Credentials
    // ----------------------------------

    if (m_ssid.isEmpty())
    {
        return;
    }

    // ----------------------------------
    // Reconnect Logic
    // ----------------------------------

    unsigned long now =
        millis();

    if (now - m_lastReconnectAttempt <
        RECONNECT_INTERVAL)
    {
        return;
    }

    m_lastReconnectAttempt =
        now;

    Serial.println();
    Serial.println(
        "Reconnecting WiFi...");

    WiFi.disconnect();

    delay(100);

    WiFi.begin(
        m_ssid.c_str(),
        m_password.c_str());
}

// --------------------------------------------------
// Status
// --------------------------------------------------

bool WiFiManager::isConnected() const
{
    return WiFi.status() ==
           WL_CONNECTED;
}

String WiFiManager::getSSID() const
{
    return m_ssid;
}