#pragma once

#include "TouchManager.h"

#include "Emotion/MoodSystem.h"
#include "Emotion/EmotionManager.h"

#include "Core/MonsterState.h"

#include "Connectivity/ConnectivityManager.h"

#include "Haptics/HapticManager.h"

class InteractionManager
{
public:

    InteractionManager(
        MoodSystem& moodSystem,
        EmotionManager& emotionManager,
        MonsterState& monsterState,
        ConnectivityManager& connectivityManager,
        HapticManager &hapticManager);

    void handleGesture(
        GestureType gesture);

private:

    MoodSystem& m_moodSystem;

    EmotionManager& m_emotionManager;

    MonsterState& m_monsterState;

    ConnectivityManager& m_connectivityManager;

    HapticManager &m_hapticManager;
};