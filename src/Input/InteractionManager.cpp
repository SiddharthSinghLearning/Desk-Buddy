#include "Input/InteractionManager.h"

InteractionManager::InteractionManager(
    MoodSystem &moodSystem,
    EmotionManager &emotionManager,
    DeskBuddyState &deskBuddyState,
    ConnectivityManager &connectivityManager,
    HapticManager &hapticManager)
    : m_moodSystem(moodSystem),
      m_emotionManager(emotionManager),
      m_deskBuddyState(deskBuddyState),
      m_connectivityManager(connectivityManager),
      m_hapticManager(hapticManager)
{
}

void InteractionManager::handleGesture(
    GestureType gesture)
{
    switch (gesture)
    {
    case GestureType::SINGLE_TAP:

        m_hapticManager.play(HapticPattern::SINGLE_TAP);
        m_moodSystem.addHappiness(5);
        m_moodSystem.addFrustration(-2);

        m_emotionManager
            .setTemporaryEmotion(
                Emotion::HAPPY,
                2000);
        

        break;

    case GestureType::DOUBLE_TAP:
                
        m_hapticManager.play(HapticPattern::DOUBLE_TAP);
        m_moodSystem.addHappiness(8);
        m_moodSystem.addEnergy(5);
        m_moodSystem.addFrustration(-3);

        m_emotionManager
            .setTemporaryEmotion(
                Emotion::EXCITED,
                3000);

        break;

    case GestureType::TRIPLE_TAP:

        m_hapticManager.play(HapticPattern::TRIPLE_TAP);
        m_moodSystem.addHappiness(12);
        m_moodSystem.addEnergy(10);
        m_moodSystem.addFrustration(-5);

        m_emotionManager
            .setTemporaryEmotion(
                Emotion::SURPRISED,
                3000);

        break;

    case GestureType::QUAD_TAP:

        m_deskBuddyState.displayMode =
            DisplayMode::TIME;

        m_deskBuddyState.displayModeStartTime =
            millis();

        Serial.println(
            "TIME VIEW REQUESTED");

        break;

    case GestureType::PENTA_TAP:

        m_deskBuddyState.displayMode =
            DisplayMode::WEATHER;

        m_deskBuddyState.displayModeStartTime =
            millis();

        Serial.println(
            "WEATHER VIEW REQUESTED");

        break;

    case GestureType::LONG_PRESS:

        m_hapticManager.play(HapticPattern::LONG_PRESS);
        m_moodSystem.addHappiness(10);
        m_moodSystem.addSleepiness(-5);
        m_moodSystem.addFrustration(-10);

        m_emotionManager
            .setTemporaryEmotion(
                Emotion::LOVE,
                4000);

        break;

    case GestureType::VERY_LONG_PRESS:

        m_hapticManager.play(HapticPattern::VERY_LONG_PRESS);
        m_moodSystem.addFrustration(25);
        m_moodSystem.addHappiness(-5);

        m_emotionManager
            .setTemporaryEmotion(
                Emotion::THINKING,
                5000);

        break;

    default:
        break;
    }
}