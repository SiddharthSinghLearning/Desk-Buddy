#pragma once

#include <Arduino.h>
#include <Preferences.h>

// --------------------------------------------------
// ResetManager
// --------------------------------------------------
//
// Manages a two-press factory reset sequence via a
// physical push button on GPIO 32 (active-LOW, internal
// pullup enabled -- wire one leg to GPIO 32, other to GND).
//
// Flow:
//   Idle      -- waiting for first press
//   Armed     -- first press received, 25s countdown running
//               (renderer shows countdown screen)
//   Confirmed -- second press within 25s: wipes NVS, restarts
//   Cancelled -- 25s expired without second press: back to Idle
//
// executeReset() clears both NVS namespaces used by this
// project ("deskbuddy" for PreferencesManager, "buddy_mem"
// for MemorySystem) then calls ESP.restart().

namespace ResetPin
{
    constexpr uint8_t PIN             = 32;
    constexpr uint32_t DEBOUNCE_MS    = 50;
    constexpr uint32_t COUNTDOWN_MS   = 25000;
}

enum class ResetState
{
    IDLE,
    ARMED,
    CONFIRMED,
    CANCELLED
};

class ResetManager
{
public:
    ResetManager();

    void begin();

    // Call at the very top of loop(), before any other
    // manager. Returns the current state so main.cpp can
    // decide whether to suppress normal rendering.
    ResetState update();

    ResetState getState() const;

    // Seconds remaining in the countdown (0 when not ARMED).
    uint8_t getSecondsRemaining() const;

    // Fraction 0.0-1.0 of countdown elapsed (for progress bar).
    float getCountdownProgress() const;

    // Wipes both NVS namespaces and restarts the device.
    // Called internally on CONFIRMED but exposed so main.cpp
    // can call it if needed.
    void executeReset();

private:
    ResetState    m_state;

    bool          m_lastPinState;
    bool          m_currentPinState;
    unsigned long m_lastDebounceTime;
    bool          m_debouncedPressed; // true = button just pressed (edge)

    unsigned long m_armedTime;        // millis() when ARMED state entered

    // Reads the debounced button and returns true on the
    // falling edge only (press moment, not hold).
    bool readPressEdge();
};