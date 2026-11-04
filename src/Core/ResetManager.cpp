#include "Core/ResetManager.h"

ResetManager::ResetManager()
    : m_state(ResetState::IDLE),
      m_lastPinState(HIGH),
      m_currentPinState(HIGH),
      m_lastDebounceTime(0),
      m_debouncedPressed(false),
      m_armedTime(0)
{
}

void ResetManager::begin()
{
    pinMode(ResetPin::PIN, INPUT_PULLUP);

    // Sample the initial pin state so we don't
    // misfire on startup if the button is held.
    m_lastPinState    = digitalRead(ResetPin::PIN);
    m_currentPinState = m_lastPinState;
}

// --------------------------------------------------
// Per-loop update
// --------------------------------------------------

ResetState ResetManager::update()
{
    bool pressed = readPressEdge();

    switch (m_state)
    {
        case ResetState::IDLE:
        {
            if (pressed)
            {
                m_state     = ResetState::ARMED;
                m_armedTime = millis();
            }
            break;
        }

        case ResetState::ARMED:
        {
            // Check countdown expiry first.
            unsigned long elapsed = millis() - m_armedTime;

            if (elapsed >= ResetPin::COUNTDOWN_MS)
            {
                // Time ran out without confirmation.
                m_state = ResetState::CANCELLED;
                break;
            }

            if (pressed)
            {
                // Second press within window -- confirm.
                m_state = ResetState::CONFIRMED;
                executeReset();
                // executeReset() calls ESP.restart() so
                // this line is never reached in practice.
            }
            break;
        }

        case ResetState::CANCELLED:
        {
            // Sit in CANCELLED for one loop so main.cpp
            // can detect the transition, then go back to IDLE.
            m_state = ResetState::IDLE;
            break;
        }

        case ResetState::CONFIRMED:
            // executeReset() restarts the device; this state
            // is never observed in normal execution.
            break;
    }

    return m_state;
}

// --------------------------------------------------
// Accessors
// --------------------------------------------------

ResetState ResetManager::getState() const
{
    return m_state;
}

uint8_t ResetManager::getSecondsRemaining() const
{
    if (m_state != ResetState::ARMED)
    {
        return 0;
    }

    unsigned long elapsed = millis() - m_armedTime;

    if (elapsed >= ResetPin::COUNTDOWN_MS)
    {
        return 0;
    }

    unsigned long remaining = ResetPin::COUNTDOWN_MS - elapsed;

    // Round up so display shows 25 at the start, 1 at the end.
    return (uint8_t)((remaining + 999) / 1000);
}

float ResetManager::getCountdownProgress() const
{
    if (m_state != ResetState::ARMED)
    {
        return 0.0f;
    }

    unsigned long elapsed = millis() - m_armedTime;

    float progress = (float)elapsed / (float)ResetPin::COUNTDOWN_MS;

    if (progress > 1.0f) return 1.0f;

    return progress;
}

// --------------------------------------------------
// Factory reset execution
// --------------------------------------------------

void ResetManager::executeReset()
{
    // NOTE: prefs.clear() on ESP32 Arduino wipes the entire
    // NVS partition regardless of namespace -- do NOT use it.
    // Remove only the specific keys we own so other system
    // data (WiFi credentials etc.) is untouched.

    // "deskbuddy" namespace -- PreferencesManager keys.
    {
        Preferences prefs;
        if (prefs.begin("deskbuddy", false))
        {
            prefs.remove("device_name");
            prefs.end();
        }
    }

    // "buddy_mem" namespace -- MemorySystem keys.
    {
        Preferences prefs;
        if (prefs.begin("buddy_mem", false))
        {
            prefs.remove("touch_wk");
            prefs.remove("ign_days");
            prefs.remove("touched_td");
            prefs.remove("bias_happy");
            prefs.remove("bias_energy");
            prefs.remove("ts_save");
            prefs.remove("ts_decay");
            prefs.remove("ts_daily");
            prefs.remove("prof_ver");
            prefs.end();
        }
    }

    // Short delay so the final NVS writes complete before
    // the restart. NVS on ESP32 uses a write-back cache;
    // end() flushes it but a small settle delay is safe.
    delay(200);

    ESP.restart();
}

// --------------------------------------------------
// Debounced edge detection
// --------------------------------------------------

bool ResetManager::readPressEdge()
{
    bool raw = digitalRead(ResetPin::PIN);

    // Restart the debounce timer whenever the raw signal
    // changes, preventing noise from resetting the timer.
    if (raw != m_lastPinState)
    {
        m_lastDebounceTime = millis();
        m_lastPinState     = raw;
    }

    bool edgeDetected = false;

    if ((millis() - m_lastDebounceTime) >= ResetPin::DEBOUNCE_MS)
    {
        // Signal has been stable long enough.
        if (raw != m_currentPinState)
        {
            m_currentPinState = raw;

            // Active-LOW: falling edge = button pressed.
            if (m_currentPinState == LOW)
            {
                edgeDetected = true;
            }
        }
    }

    return edgeDetected;
}