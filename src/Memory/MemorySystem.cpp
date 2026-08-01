#include "Memory/MemorySystem.h"

const char* MemorySystem::NVS_NAMESPACE    = "buddy_mem";
const char* MemorySystem::KEY_TOUCH_COUNT  = "touch_wk";
const char* MemorySystem::KEY_IGNORED_DAYS = "ign_days";
const char* MemorySystem::KEY_TOUCHED_TODAY= "touched_td";
const char* MemorySystem::KEY_HAPPY_BIAS   = "bias_happy";
const char* MemorySystem::KEY_ENERGY_BIAS  = "bias_energy";
const char* MemorySystem::KEY_LAST_SAVE    = "ts_save";
const char* MemorySystem::KEY_LAST_DECAY   = "ts_decay";
const char* MemorySystem::KEY_LAST_DAILY   = "ts_daily";
const char* MemorySystem::KEY_VERSION      = "prof_ver";

MemorySystem::MemorySystem()
    : m_dirty(false)
{
}

void MemorySystem::begin(MoodEmotionMapper& mapper)
{
    loadFromNVS();
    applyBiasToMapper(mapper);
}

void MemorySystem::update(MoodEmotionMapper& mapper)
{
    unsigned long now = millis();

    if (now - m_profile.lastDailyTimestamp >= DAILY_INTERVAL_MS)
    {
        m_profile.lastDailyTimestamp = now;
        runDailyUpdate(mapper);
        m_dirty = true;
    }

    if (now - m_profile.lastDecayTimestamp >= WEEKLY_INTERVAL_MS)
    {
        m_profile.lastDecayTimestamp = now;
        runWeeklyDecay();

        // Re-apply after decay so the mapper reflects the
        // new (lower) lean values immediately.
        applyBiasToMapper(mapper);
        m_dirty = true;
    }

    static constexpr uint32_t SAVE_INTERVAL_MS = 120000UL; // 2 min

    if (m_dirty &&
        (now - m_profile.lastSaveTimestamp >= SAVE_INTERVAL_MS))
    {
        saveToNVS();
        m_dirty = false;
    }
}

void MemorySystem::recordTouch()
{
    if (m_profile.touchCountThisWeek < 65535)
    {
        m_profile.touchCountThisWeek++;
    }

    m_profile.ignoredDaysStreak     = 0;
    m_profile.touchedSinceLastDaily = true;

    // Save immediately on touch so power cycles
    // never lose a recorded interaction.
    saveToNVS();
    m_dirty = false;
}

void MemorySystem::runDailyUpdate(MoodEmotionMapper& mapper)
{
    if (m_profile.touchedSinceLastDaily)
    {
        m_profile.happinessBias = clampBias(
            m_profile.happinessBias + 1,
            HAPPINESS_BIAS_MIN,
            HAPPINESS_BIAS_MAX);

        m_profile.energyBias = clampBias(
            m_profile.energyBias + 1,
            ENERGY_BIAS_MIN,
            ENERGY_BIAS_MAX);
    }
    else
    {
        m_profile.ignoredDaysStreak++;

        m_profile.happinessBias = clampBias(
            m_profile.happinessBias - 1,
            HAPPINESS_BIAS_MIN,
            HAPPINESS_BIAS_MAX);

        m_profile.energyBias = clampBias(
            m_profile.energyBias - 1,
            ENERGY_BIAS_MIN,
            ENERGY_BIAS_MAX);
    }

    m_profile.touchedSinceLastDaily = false;

    applyBiasToMapper(mapper);

    // Save immediately -- daily updates are infrequent
    // and must survive a power cycle.
    saveToNVS();
    m_dirty = false;
}

void MemorySystem::runWeeklyDecay()
{
    auto decayTowardZero = [](int8_t value) -> int8_t
    {
        if (value > 0)
        {
            int8_t decay  = (int8_t)((value / 10) + 1);
            int8_t result = value - decay;
            return (result < 0) ? (int8_t)0 : result;
        }
        else if (value < 0)
        {
            int8_t decay  = (int8_t)((-value / 10) + 1);
            int8_t result = value + decay;
            return (result > 0) ? (int8_t)0 : result;
        }
        return 0;
    };

    m_profile.happinessBias      = decayTowardZero(m_profile.happinessBias);
    m_profile.energyBias         = decayTowardZero(m_profile.energyBias);
    m_profile.touchCountThisWeek = 0;

    // Save immediately after decay.
    saveToNVS();
    m_dirty = false;
}

void MemorySystem::applyBiasToMapper(MoodEmotionMapper& mapper)
{
    // Convert int8 bias (-20..+20 / -10..+10) to float lean
    // (-0.10..+0.10). Division maps the full range to MAX_LEAN.
    float happinessLean =
        (m_profile.happinessBias / 20.0f) * MAX_LEAN;

    float energyLean =
        (m_profile.energyBias / 10.0f) * MAX_LEAN;

    mapper.setPersonalityBias(happinessLean, energyLean);
}

void MemorySystem::loadFromNVS()
{
    if (!m_prefs.begin(NVS_NAMESPACE, false))
    {
        Serial.println("[MemorySystem] NVS open failed, using defaults");
        return;
    }

    uint8_t version = m_prefs.getUChar(KEY_VERSION, 0);

    if (version != 1)
    {
        m_prefs.end();
        Serial.println("[MemorySystem] No profile found, starting fresh");
        return;
    }

    m_profile.touchCountThisWeek    = m_prefs.getUShort(KEY_TOUCH_COUNT, 0);
    m_profile.ignoredDaysStreak     = m_prefs.getUChar(KEY_IGNORED_DAYS, 0);
    m_profile.touchedSinceLastDaily = (bool)m_prefs.getUChar(KEY_TOUCHED_TODAY, 0);
    m_profile.happinessBias         = (int8_t)m_prefs.getChar(KEY_HAPPY_BIAS, 0);
    m_profile.energyBias            = (int8_t)m_prefs.getChar(KEY_ENERGY_BIAS, 0);
    m_profile.lastSaveTimestamp     = m_prefs.getULong(KEY_LAST_SAVE, 0);
    m_profile.lastDecayTimestamp    = m_prefs.getULong(KEY_LAST_DECAY, 0);
    m_profile.lastDailyTimestamp    = m_prefs.getULong(KEY_LAST_DAILY, 0);
    m_profile.profileVersion        = version;

    m_prefs.end();

    Serial.println("[MemorySystem] Profile loaded from NVS");
    Serial.print("  happinessBias=");
    Serial.print((int)m_profile.happinessBias);
    Serial.print("  energyBias=");
    Serial.print((int)m_profile.energyBias);
    Serial.print("  ignoredDays=");
    Serial.print((int)m_profile.ignoredDaysStreak);
    Serial.print("  touchedSinceLastDaily=");
    Serial.println(m_profile.touchedSinceLastDaily ? "yes" : "no");
}

void MemorySystem::saveToNVS()
{
    if (!m_prefs.begin(NVS_NAMESPACE, false))
    {
        Serial.println("[MemorySystem] NVS open failed on save");
        return;
    }

    m_profile.lastSaveTimestamp = millis();

    m_prefs.putUChar(KEY_VERSION,        m_profile.profileVersion);
    m_prefs.putUShort(KEY_TOUCH_COUNT,   m_profile.touchCountThisWeek);
    m_prefs.putUChar(KEY_IGNORED_DAYS,   m_profile.ignoredDaysStreak);
    m_prefs.putUChar(KEY_TOUCHED_TODAY,  (uint8_t)m_profile.touchedSinceLastDaily);
    m_prefs.putChar(KEY_HAPPY_BIAS,      (char)m_profile.happinessBias);
    m_prefs.putChar(KEY_ENERGY_BIAS,     (char)m_profile.energyBias);
    m_prefs.putULong(KEY_LAST_SAVE,      m_profile.lastSaveTimestamp);
    m_prefs.putULong(KEY_LAST_DECAY,     m_profile.lastDecayTimestamp);
    m_prefs.putULong(KEY_LAST_DAILY,     m_profile.lastDailyTimestamp);

    m_prefs.end();
}

int8_t MemorySystem::getHappinessBias() const { return m_profile.happinessBias; }
int8_t MemorySystem::getEnergyBias()    const { return m_profile.energyBias; }
uint8_t MemorySystem::getIgnoredDaysStreak()  const { return m_profile.ignoredDaysStreak; }
uint16_t MemorySystem::getTouchCountThisWeek() const { return m_profile.touchCountThisWeek; }

int8_t MemorySystem::clampBias(int value, int8_t minVal, int8_t maxVal)
{
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return (int8_t)value;
}