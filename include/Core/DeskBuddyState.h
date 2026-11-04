#pragma once

#include "Emotion/EmotionManager.h"

enum class DisplayMode
{
    FACE,
    TIME,
    WEATHER
};

struct DeskBuddyState
{
    Emotion currentEmotion = Emotion::IDLE;

    int happiness = 50;
    int energy = 50;
    int sleepiness = 50;
    int frustration = 0;

    DisplayMode displayMode =
        DisplayMode::FACE;

    unsigned long
        displayModeStartTime = 0;
};

