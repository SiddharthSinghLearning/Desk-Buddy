#pragma once

#include <Arduino.h>

enum class Emotion
{
    IDLE,
    HAPPY,
    EXCITED,
    SAD,
    ANGRY,
    SLEEPY,
    THINKING,
    SURPRISED,
    LOVE
};

class EmotionManager
{
public:
    EmotionManager();

    void update();

    Emotion getCurrentEmotion() const;

    void setBaseEmotion(Emotion emotion);

    void setTemporaryEmotion(
        Emotion emotion,
        unsigned long durationMs);

private:
    Emotion m_baseEmotion;
    Emotion m_currentEmotion;

    bool m_hasTemporaryEmotion;

    unsigned long m_overrideStartTime;
    unsigned long m_overrideDuration;
};