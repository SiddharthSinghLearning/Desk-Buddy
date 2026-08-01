#pragma once

#include <Arduino.h>

#include "Emotion/EmotionManager.h"
#include "Emotion/MoodSystem.h"
#include "Emotion/MoodEmotionMapper.h"

#include "Input/TouchManager.h"

#include "Memory/MemorySystem.h"

#include "Buzzer/BuzzerManager.h"

#include "Notification/PhoneNotification.h"

// --------------------------------------------------
// Time of day
// --------------------------------------------------

enum class TimeOfDay
{
    UNKNOWN,   // no time sync yet
    MORNING,   // 06:00 - 11:59
    AFTERNOON, // 12:00 - 17:59
    EVENING,   // 18:00 - 21:59
    NIGHT      // 22:00 - 05:59
};

// --------------------------------------------------
// Weather condition (simplified from raw string)
// --------------------------------------------------

enum class WeatherCondition
{
    UNKNOWN,
    SUNNY,
    CLOUDY,
    RAIN,
    STORM
};

// --------------------------------------------------
// Battery state
// --------------------------------------------------

enum class BatteryState
{
    UNKNOWN,
    high,      // > 60%
    medium,    // 30-60%
    low,       // 10-30%
    critical,  // < 10%
    charging
};

// --------------------------------------------------
// PersonalityEngine
// --------------------------------------------------
//
// The single facade that owns all personality logic.
// It reads context (time, weather, battery, memory),
// applies it to MoodSystem, manages emotion transitions
// with proper cooldowns, and dispatches sounds.
//
// main.cpp replaces its scattered calls to MoodSystem,
// EmotionManager, and InteractionManager with calls
// to PersonalityEngine instead. Hardware layers
// (LEDManager, AnimationEngine) still read from
// EmotionManager directly -- PersonalityEngine does
// not own rendering.

class PersonalityEngine
{
public:
    PersonalityEngine(
        MoodSystem&         moodSystem,
        EmotionManager&     emotionManager,
        MoodEmotionMapper&  moodEmotionMapper,
        MemorySystem&       memorySystem,
        BuzzerManager&      buzzerManager);

    // Call once in setup().
    void begin();

    // Call every loop(). Drives all timed updates:
    // mood decay context, routine shifts, idle nudges,
    // emotion transition stabilization, memory sync.
    void update();

    // Touch event -- replaces InteractionManager::handleGesture().
    void onGesture(GestureType gesture);

    // Context setters -- called whenever external data changes.
    void onTimeUpdated(int hour);
    void onWeatherUpdated(const String& condition);
    void onBatteryChanged(int percent, bool charging);
    void onNotificationReceived(NotificationType type);
    void onNotificationCleared();

    // Read-only state for debug / LED / render layers.
    Emotion      getCurrentEmotion()   const;
    TimeOfDay    getTimeOfDay()        const;
    WeatherCondition getWeather()      const;
    BatteryState getBatteryState()     const;

private:
    MoodSystem&        m_moodSystem;
    EmotionManager&    m_emotionManager;
    MoodEmotionMapper& m_moodEmotionMapper;
    MemorySystem&      m_memorySystem;
    BuzzerManager&     m_buzzerManager;

    // Context
    TimeOfDay        m_timeOfDay;
    WeatherCondition m_weather;
    BatteryState     m_batteryState;

    // Emotion transition stabilization.
    // The candidate emotion must be dominant for
    // TRANSITION_COOLDOWN_MS before it becomes the
    // committed base emotion. Prevents rapid flickering
    // when scores are close.
    Emotion       m_candidateEmotion;
    unsigned long m_candidateStartTime;
    Emotion       m_committedEmotion;

    static constexpr unsigned long TRANSITION_COOLDOWN_MS = 3000;

    // Routine: time-of-day mood shift applied once per
    // time-period change (not every loop).
    TimeOfDay m_lastRoutineTimeOfDay;

    // Context influence: applied once when context changes,
    // not accumulated every loop.
    WeatherCondition m_lastWeatherApplied;
    BatteryState     m_lastBatteryApplied;

    // Random idle nudge: small random mood variation
    // applied every IDLE_NUDGE_INTERVAL_MS to keep the
    // buddy from feeling completely static between touches.
    unsigned long m_lastIdleNudgeTime;
    static constexpr unsigned long IDLE_NUDGE_INTERVAL_MS = 300000UL; // 5 min

    // Tracks last emotion for buzzer change detection.
    Emotion m_lastSoundEmotion;

    // Internal helpers
    void applyRoutine(TimeOfDay tod);
    void applyWeatherInfluence(WeatherCondition weather);
    void applyBatteryInfluence(BatteryState battery);
    void applyIdleNudge();
    void updateEmotionTransition();

    static TimeOfDay    classifyHour(int hour);
    static WeatherCondition classifyWeather(const String& condition);
    static BatteryState classifyBattery(int percent, bool charging);

    static int8_t randomVariation(int8_t range);
};