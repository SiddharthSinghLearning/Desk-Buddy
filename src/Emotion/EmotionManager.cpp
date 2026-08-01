#include "Emotion/EmotionManager.h"

EmotionManager::EmotionManager()
{
    m_baseEmotion = Emotion::IDLE;
    m_currentEmotion = Emotion::IDLE;

    m_hasTemporaryEmotion = false;

    m_overrideStartTime = 0;
    m_overrideDuration = 0;
}

void EmotionManager::update()
{
    if (m_hasTemporaryEmotion)
    {
        if (millis() - m_overrideStartTime >=
            m_overrideDuration)
        {
            m_hasTemporaryEmotion = false;

            m_currentEmotion =
                m_baseEmotion;
        }
    }
}

Emotion EmotionManager::getCurrentEmotion() const
{
    return m_currentEmotion;
}

void EmotionManager::setBaseEmotion(
    Emotion emotion)
{
    m_baseEmotion = emotion;

    if (!m_hasTemporaryEmotion)
    {
        m_currentEmotion = emotion;
    }
}

void EmotionManager::setTemporaryEmotion(
    Emotion emotion,
    unsigned long durationMs)
{
    m_hasTemporaryEmotion = true;

    m_currentEmotion = emotion;

    m_overrideStartTime = millis();
    m_overrideDuration = durationMs;
}