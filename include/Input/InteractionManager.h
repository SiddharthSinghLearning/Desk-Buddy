#pragma once

#include "TouchManager.h"

#include "Emotion/MoodSystem.h"
#include "Emotion/EmotionManager.h"

#include "Core/DeskBuddyState.h"

#include "Connectivity/ConnectivityManager.h"

#include "Haptics/HapticManager.h"

class InteractionManager
{
public:

    InteractionManager(
        MoodSystem& moodSystem,
        EmotionManager& emotionManager,
        DeskBuddyState& deskBuddyState,
        ConnectivityManager& connectivityManager,
        HapticManager &hapticManager);

    void handleGesture(
        GestureType gesture);

private:

    MoodSystem& m_moodSystem;

    EmotionManager& m_emotionManager;

    DeskBuddyState& m_deskBuddyState;

    ConnectivityManager& m_connectivityManager;

    HapticManager &m_hapticManager;
};