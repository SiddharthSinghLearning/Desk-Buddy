#include "Connectivity/TimeManager.h"

#include <time.h>

// --------------------------------------------------
// Constructor
// --------------------------------------------------

TimeManager::TimeManager()
    : m_timeValid(false),
      m_lastSyncCheck(0)
{
}

// --------------------------------------------------
// Begin
// --------------------------------------------------

bool TimeManager::begin()
{
    configTime(
        19800,     // IST UTC+5:30
        0,
        "pool.ntp.org",
        "time.nist.gov");

    Serial.println(
        "NTP Started");

    return true;
}

// --------------------------------------------------
// Update
// --------------------------------------------------

void TimeManager::update()
{
    if (millis() -
        m_lastSyncCheck < 5000)
    {
        return;
    }

    m_lastSyncCheck = millis();

    struct tm timeinfo;

    m_timeValid =
        getLocalTime(
            &timeinfo,
            100);
}

// --------------------------------------------------
// Status
// --------------------------------------------------

bool TimeManager::isTimeValid() const
{
    return m_timeValid;
}

// --------------------------------------------------
// Time String
// --------------------------------------------------

String TimeManager::getTimeString() const
{
    struct tm timeInfo;

    if (!getLocalTime(&timeInfo))
    {
        return "--:--";
    }

    int hour = timeInfo.tm_hour;

    String amPm = "AM";

    if (hour >= 12)
    {
        amPm = "PM";
    }

    hour %= 12;

    char buffer[16];

    snprintf(
        buffer,
        sizeof(buffer),
        "%02d:%02d %s",
        hour,
        timeInfo.tm_min,
        amPm.c_str());

    return String(buffer);
}

// --------------------------------------------------
// Date String
// --------------------------------------------------

String TimeManager::getDateString() const
{
    struct tm timeinfo;

    if (!getLocalTime(
            &timeinfo,
            100))
    {
        return "---";
    }

    char buffer[32];

    strftime(
        buffer,
        sizeof(buffer),
        "%d %b %Y",
        &timeinfo);

    return String(buffer);
}