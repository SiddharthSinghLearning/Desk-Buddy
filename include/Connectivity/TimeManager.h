#pragma once

#include <Arduino.h>

class TimeManager
{
public:

    TimeManager();

    bool begin();

    void update();

    bool isTimeValid() const;

    String getTimeString() const;

    String getDateString() const;

private:

    bool m_timeValid;

    unsigned long m_lastSyncCheck;
};