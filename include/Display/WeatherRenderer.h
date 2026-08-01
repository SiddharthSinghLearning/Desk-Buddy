#pragma once

#include "Display/DisplayManager.h"
#include "Connectivity/WeatherManager.h"

class WeatherRenderer
{
public:

    WeatherRenderer(
        DisplayManager& displayManager);

    void draw(
        const WeatherData& weather);

private:

    DisplayManager& m_displayManager;
};