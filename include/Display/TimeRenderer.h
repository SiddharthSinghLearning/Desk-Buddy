#pragma once

#include <Arduino.h>

#include "Display/DisplayManager.h"

class TimeRenderer
{
public:

    TimeRenderer(
        DisplayManager& displayManager);

    void draw(
        const String& time,
        const String& date);

private:

    DisplayManager& m_displayManager;
};