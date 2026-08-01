#pragma once

#include "Emotion/MoodSystem.h"
#include "EmotionManager.h"

class MoodEmotionMapper
{
public:
    Emotion determineEmotion(
        const MoodSystem& moodSystem) const;

    void setPersonalityBias(
        float happinessLean,
        float energyLean);

private:
    float m_happinessLean = 0.0f;
    float m_energyLean = 0.0f;
};