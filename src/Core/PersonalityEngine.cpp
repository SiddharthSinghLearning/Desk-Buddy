#include "Core/PersonalityEngine.h"

// --------------------------------------------------
// Construction
// --------------------------------------------------

PersonalityEngine::PersonalityEngine(
    MoodSystem&        moodSystem,
    EmotionManager&    emotionManager,
    MoodEmotionMapper& moodEmotionMapper,
    MemorySystem&      memorySystem,
    BuzzerManager&     buzzerManager)
    : m_moodSystem(moodSystem),
      m_emotionManager(emotionManager),
      m_moodEmotionMapper(moodEmotionMapper),
      m_memorySystem(memorySystem),
      m_buzzerManager(buzzerManager),
      m_timeOfDay(TimeOfDay::UNKNOWN),
      m_weather(WeatherCondition::UNKNOWN),
      m_batteryState(BatteryState::UNKNOWN),
      m_candidateEmotion(Emotion::IDLE),
      m_candidateStartTime(0),
      m_committedEmotion(Emotion::IDLE),
      m_lastRoutineTimeOfDay(TimeOfDay::UNKNOWN),
      m_lastWeatherApplied(WeatherCondition::UNKNOWN),
      m_lastBatteryApplied(BatteryState::UNKNOWN),
      m_lastIdleNudgeTime(0),
      m_lastSoundEmotion(Emotion::IDLE)
{
}

// --------------------------------------------------
// Begin
// --------------------------------------------------

void PersonalityEngine::begin()
{
    // MemorySystem loads NVS profile and applies
    // personality lean to the mapper.
    m_memorySystem.begin(m_moodEmotionMapper);
}

// --------------------------------------------------
// Per-loop update
// --------------------------------------------------

void PersonalityEngine::update()
{
    // Update core systems.
    m_moodSystem.update();
    m_emotionManager.update();

    // Sync memory (daily/weekly timers fire internally).
    m_memorySystem.update(m_moodEmotionMapper);

    // Apply small random idle nudges periodically.
    applyIdleNudge();

    // Determine base emotion from mood scores and
    // stabilize through cooldown before committing.
    updateEmotionTransition();

    // Play sound if emotion changed.
    Emotion current = m_emotionManager.getCurrentEmotion();

    if (current != m_lastSoundEmotion)
    {
        m_buzzerManager.playEmotionSound(current);
        m_lastSoundEmotion = current;
    }

    // Update buzzer playback.
    m_buzzerManager.update();
}

// --------------------------------------------------
// Touch gestures
// --------------------------------------------------

void PersonalityEngine::onGesture(GestureType gesture)
{
    if (gesture == GestureType::NONE)
    {
        return;
    }

    // Record in memory system.
    m_memorySystem.recordTouch();

    // Play gesture sound.
    m_buzzerManager.playGestureSound(gesture);

    // Apply mood and temporary emotion per gesture.
    switch (gesture)
    {
        case GestureType::SINGLE_TAP:
            m_moodSystem.addHappiness(5);
            m_moodSystem.addFrustration(-2);
            m_emotionManager.setTemporaryEmotion(Emotion::HAPPY, 2000);
            break;

        case GestureType::DOUBLE_TAP:
            m_moodSystem.addHappiness(8);
            m_moodSystem.addEnergy(5);
            m_moodSystem.addFrustration(-3);
            m_emotionManager.setTemporaryEmotion(Emotion::EXCITED, 3000);
            break;

        case GestureType::TRIPLE_TAP:
            m_moodSystem.addHappiness(12);
            m_moodSystem.addEnergy(10);
            m_moodSystem.addFrustration(-5);
            m_emotionManager.setTemporaryEmotion(Emotion::SURPRISED, 3000);
            break;

        case GestureType::LONG_PRESS:
            m_moodSystem.addHappiness(10);
            m_moodSystem.addSleepiness(-5);
            m_moodSystem.addFrustration(-10);
            m_emotionManager.setTemporaryEmotion(Emotion::LOVE, 4000);
            break;

        case GestureType::VERY_LONG_PRESS:
            m_moodSystem.addFrustration(25);
            m_moodSystem.addHappiness(-5);
            m_emotionManager.setTemporaryEmotion(Emotion::THINKING, 5000);
            break;

        default:
            break;
    }
}

// --------------------------------------------------
// Context: time of day
// --------------------------------------------------

void PersonalityEngine::onTimeUpdated(int hour)
{
    TimeOfDay tod = classifyHour(hour);

    if (tod == m_timeOfDay)
    {
        return;
    }

    m_timeOfDay = tod;

    // Only apply routine when the period actually changes,
    // not every time onTimeUpdated() is called.
    if (tod != m_lastRoutineTimeOfDay)
    {
        applyRoutine(tod);
        m_lastRoutineTimeOfDay = tod;
    }
}

// --------------------------------------------------
// Context: weather
// --------------------------------------------------

void PersonalityEngine::onWeatherUpdated(const String& condition)
{
    WeatherCondition wc = classifyWeather(condition);

    if (wc == m_weather)
    {
        return;
    }

    m_weather = wc;

    if (wc != m_lastWeatherApplied)
    {
        applyWeatherInfluence(wc);
        m_lastWeatherApplied = wc;
    }
}

// --------------------------------------------------
// Context: battery
// --------------------------------------------------

void PersonalityEngine::onBatteryChanged(int percent, bool charging)
{
    BatteryState bs = classifyBattery(percent, charging);

    if (bs == m_batteryState)
    {
        return;
    }

    m_batteryState = bs;

    if (bs != m_lastBatteryApplied)
    {
        applyBatteryInfluence(bs);
        m_lastBatteryApplied = bs;
    }
}

// --------------------------------------------------
// Context: notifications
// --------------------------------------------------

void PersonalityEngine::onNotificationReceived(NotificationType type)
{
    m_buzzerManager.playNotificationSound(type);

    // Notifications briefly affect mood.
    switch (type)
    {
        case NotificationType::CALL:
            m_moodSystem.addEnergy(5);
            m_emotionManager.setTemporaryEmotion(Emotion::SURPRISED, 3000);
            break;

        case NotificationType::MESSAGE:
            m_moodSystem.addHappiness(3);
            m_emotionManager.setTemporaryEmotion(Emotion::HAPPY, 2000);
            break;

        case NotificationType::NOTIFICATION:
            m_moodSystem.addHappiness(2);
            break;

        default:
            break;
    }
}

void PersonalityEngine::onNotificationCleared()
{
    m_buzzerManager.stopNotification();
}

// --------------------------------------------------
// Routine: time-of-day mood shifts
// --------------------------------------------------

void PersonalityEngine::applyRoutine(TimeOfDay tod)
{
    switch (tod)
    {
        case TimeOfDay::MORNING:
            // Wakes up with moderate energy and happiness.
            // Not full -- needs the day to develop.
            m_moodSystem.addHappiness(10);
            m_moodSystem.addEnergy(15);
            m_moodSystem.addSleepiness(-20);
            m_moodSystem.addFrustration(-5);
            break;

        case TimeOfDay::AFTERNOON:
            // Peak activity. Small energy boost.
            m_moodSystem.addEnergy(5);
            m_moodSystem.addSleepiness(-5);
            break;

        case TimeOfDay::EVENING:
            // Starts winding down. Slightly relaxed.
            m_moodSystem.addHappiness(3);
            m_moodSystem.addEnergy(-5);
            m_moodSystem.addSleepiness(8);
            break;

        case TimeOfDay::NIGHT:
            // Sleepy, reduced activity. Happiness dims.
            m_moodSystem.addEnergy(-10);
            m_moodSystem.addSleepiness(20);
            m_moodSystem.addHappiness(-5);
            break;

        case TimeOfDay::UNKNOWN:
        default:
            break;
    }
}

// --------------------------------------------------
// Weather influence on mood
// --------------------------------------------------

void PersonalityEngine::applyWeatherInfluence(WeatherCondition weather)
{
    // Weather nudges mood, it does not override it.
    // A buddy that is already sad stays sad in sunshine;
    // it just has a slightly easier path to happy.
    switch (weather)
    {
        case WeatherCondition::SUNNY:
            m_moodSystem.addHappiness(8);
            m_moodSystem.addEnergy(5);
            m_moodSystem.addSleepiness(-5);
            break;

        case WeatherCondition::CLOUDY:
            // Relaxed, not unhappy.
            m_moodSystem.addHappiness(-3);
            m_moodSystem.addSleepiness(5);
            break;

        case WeatherCondition::RAIN:
            m_moodSystem.addHappiness(-5);
            m_moodSystem.addEnergy(-5);
            m_moodSystem.addSleepiness(10);
            break;

        case WeatherCondition::STORM:
            m_moodSystem.addHappiness(-8);
            m_moodSystem.addFrustration(5);
            m_moodSystem.addEnergy(-5);
            m_emotionManager.setTemporaryEmotion(Emotion::SURPRISED, 3000);
            break;

        case WeatherCondition::UNKNOWN:
        default:
            break;
    }
}

// --------------------------------------------------
// Battery influence on mood
// --------------------------------------------------

void PersonalityEngine::applyBatteryInfluence(BatteryState battery)
{
    switch (battery)
    {
        case BatteryState::high:
            m_moodSystem.addEnergy(5);
            break;

        case BatteryState::medium:
            // Neutral -- no change.
            break;

        case BatteryState::low:
            m_moodSystem.addEnergy(-8);
            m_moodSystem.addSleepiness(8);
            m_moodSystem.addHappiness(-5);
            break;

        case BatteryState::critical:
            m_moodSystem.addEnergy(-15);
            m_moodSystem.addSleepiness(15);
            m_moodSystem.addHappiness(-10);
            m_emotionManager.setTemporaryEmotion(Emotion::SAD, 5000);
            break;

        case BatteryState::charging:
            m_moodSystem.addHappiness(5);
            m_moodSystem.addEnergy(5);
            m_emotionManager.setTemporaryEmotion(Emotion::HAPPY, 3000);
            break;

        case BatteryState::UNKNOWN:
        default:
            break;
    }
}

// --------------------------------------------------
// Idle nudge: small random mood variation
// --------------------------------------------------

void PersonalityEngine::applyIdleNudge()
{
    unsigned long now = millis();

    if (now - m_lastIdleNudgeTime < IDLE_NUDGE_INTERVAL_MS)
    {
        return;
    }

    m_lastIdleNudgeTime = now;

    // Small controlled random variation (+/-3 happiness,
    // +/-2 energy) so the buddy never feels completely
    // static between touches. Frustration is not randomly
    // nudged -- it should only change from real causes.
    m_moodSystem.addHappiness(randomVariation(3));
    m_moodSystem.addEnergy(randomVariation(2));
}

// --------------------------------------------------
// Emotion transition stabilization
// --------------------------------------------------
//
// MoodEmotionMapper produces a winner every loop. If that
// winner is different from the currently committed emotion,
// we start a cooldown timer. Only when the same candidate
// has been dominant for TRANSITION_COOLDOWN_MS do we
// commit it as the new base emotion. This prevents rapid
// oscillation when two emotion scores are close.

void PersonalityEngine::updateEmotionTransition()
{
    Emotion candidate =
        m_moodEmotionMapper.determineEmotion(m_moodSystem);

    if (candidate != m_candidateEmotion)
    {
        // New candidate -- restart the timer.
        m_candidateEmotion    = candidate;
        m_candidateStartTime  = millis();
    }
    else if (
        candidate != m_committedEmotion &&
        millis() - m_candidateStartTime >= TRANSITION_COOLDOWN_MS)
    {
        // Candidate has been stable long enough -- commit it.
        m_committedEmotion = candidate;
        m_emotionManager.setBaseEmotion(candidate);
    }
}

// --------------------------------------------------
// Read-only accessors
// --------------------------------------------------

Emotion PersonalityEngine::getCurrentEmotion() const
{
    return m_emotionManager.getCurrentEmotion();
}

TimeOfDay PersonalityEngine::getTimeOfDay() const
{
    return m_timeOfDay;
}

WeatherCondition PersonalityEngine::getWeather() const
{
    return m_weather;
}

BatteryState PersonalityEngine::getBatteryState() const
{
    return m_batteryState;
}

// --------------------------------------------------
// Classification helpers
// --------------------------------------------------

TimeOfDay PersonalityEngine::classifyHour(int hour)
{
    if (hour >= 6  && hour < 12) return TimeOfDay::MORNING;
    if (hour >= 12 && hour < 18) return TimeOfDay::AFTERNOON;
    if (hour >= 18 && hour < 22) return TimeOfDay::EVENING;

    return TimeOfDay::NIGHT;
}

WeatherCondition PersonalityEngine::classifyWeather(
    const String& condition)
{
    // Convert to lowercase C-string for portable matching
    // that works on both Arduino String and std::string.
    const char* raw = condition.c_str();
    char lower[64];
    uint8_t i = 0;
    while (raw[i] && i < 63)
    {
        lower[i] = (char)tolower((unsigned char)raw[i]);
        i++;
    }
    lower[i] = '\0';

    auto contains = [&](const char* sub) -> bool
    {
        return strstr(lower, sub) != nullptr;
    };
    // WeatherData.condition is a raw string from the API.
    // Match case-insensitively against common descriptors.



    if (contains("storm") ||
        contains("thunder") ||
        contains("tornado"))
    {
        return WeatherCondition::STORM;
    }

    if (contains("rain") ||
        contains("drizzle") ||
        contains("shower") ||
        contains("sleet") ||
        contains("snow"))
    {
        return WeatherCondition::RAIN;
    }

    if (contains("cloud") ||
        contains("overcast") ||
        contains("mist") ||
        contains("fog") ||
        contains("haze"))
    {
        return WeatherCondition::CLOUDY;
    }

    if (contains("clear") ||
        contains("sunny") ||
        contains("sun") ||
        contains("fair"))
    {
        return WeatherCondition::SUNNY;
    }

    return WeatherCondition::UNKNOWN;
}

BatteryState PersonalityEngine::classifyBattery(
    int percent, bool charging)
{
    if (charging)      return BatteryState::charging;
    if (percent > 60)  return BatteryState::high;
    if (percent > 30)  return BatteryState::medium;
    if (percent > 10)  return BatteryState::low;

    return BatteryState::critical;
}

// --------------------------------------------------
// Utility
// --------------------------------------------------

int8_t PersonalityEngine::randomVariation(int8_t range)
{
    // Returns a value in [-range, +range].
    return (int8_t)(random(0, range * 2 + 1) - range);
}