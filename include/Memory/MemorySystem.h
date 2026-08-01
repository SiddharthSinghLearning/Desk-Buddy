#pragma once

#include <Arduino.h>
#include <Preferences.h>

#include "Emotion/MoodEmotionMapper.h"

struct PersonalityProfile
{
    uint16_t touchCountThisWeek;
    uint8_t  ignoredDaysStreak;
    bool     touchedSinceLastDaily;

    int8_t happinessBias;  // -20..+20
    int8_t energyBias;     // -10..+10

    uint32_t lastSaveTimestamp;
    uint32_t lastDecayTimestamp;
    uint32_t lastDailyTimestamp;

    uint8_t profileVersion;

    PersonalityProfile()
        : touchCountThisWeek(0),
          ignoredDaysStreak(0),
          touchedSinceLastDaily(false),
          happinessBias(0),
          energyBias(0),
          lastSaveTimestamp(0),
          lastDecayTimestamp(0),
          lastDailyTimestamp(0),
          profileVersion(1)
    {
    }
};

class MemorySystem
{
public:
    MemorySystem();

    // begin() now takes the mapper so it can apply
    // personality lean at boot without touching MoodSystem
    // values directly.
    void begin(MoodEmotionMapper& mapper);

    void update(MoodEmotionMapper& mapper);

    void recordTouch();

    int8_t   getHappinessBias()      const;
    int8_t   getEnergyBias()         const;
    uint8_t  getIgnoredDaysStreak()  const;
    uint16_t getTouchCountThisWeek() const;

private:
    Preferences m_prefs;
    PersonalityProfile m_profile;
    bool m_dirty;

    static constexpr uint32_t DAILY_INTERVAL_MS  = 86400000UL;
    static constexpr uint32_t WEEKLY_INTERVAL_MS = 604800000UL;

    static constexpr int8_t HAPPINESS_BIAS_MAX =  20;
    static constexpr int8_t HAPPINESS_BIAS_MIN = -20;
    static constexpr int8_t ENERGY_BIAS_MAX    =  10;
    static constexpr int8_t ENERGY_BIAS_MIN    = -10;

    // Max score nudge at full bias. +/-0.10 means a 10%
    // weight shift on the winning score -- enough to tip
    // close calls, not enough to force outcomes.
    static constexpr float MAX_LEAN = 0.10f;

    static const char* NVS_NAMESPACE;
    static const char* KEY_TOUCH_COUNT;
    static const char* KEY_IGNORED_DAYS;
    static const char* KEY_TOUCHED_TODAY;
    static const char* KEY_HAPPY_BIAS;
    static const char* KEY_ENERGY_BIAS;
    static const char* KEY_LAST_SAVE;
    static const char* KEY_LAST_DECAY;
    static const char* KEY_LAST_DAILY;
    static const char* KEY_VERSION;

    void loadFromNVS();
    void saveToNVS();

    void runDailyUpdate(MoodEmotionMapper& mapper);
    void runWeeklyDecay();

    // Converts stored int8 bias values to float lean range
    // and pushes them to the mapper. No MoodSystem values
    // are touched -- this is score-level influence only.
    void applyBiasToMapper(MoodEmotionMapper& mapper);

    static int8_t clampBias(int value, int8_t minVal, int8_t maxVal);
};