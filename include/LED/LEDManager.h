#pragma once

#include <Arduino.h>

#include "Emotion/EmotionManager.h"
#include "Core/DeskBuddyState.h"
#include "Notification/PhoneNotification.h"

// --------------------------------------------------
// LED hardware layout
// --------------------------------------------------
//
// 5x individually wired white LEDs (PWM) + 1 status RGB
// (each color on its own GPIO, also PWM). No addressable
// strip is used; every LED is driven independently.

namespace LedPins
{
    constexpr uint8_t WHITE_COUNT = 5;

    constexpr uint8_t WHITE[WHITE_COUNT] = {13, 18, 19, 23, 27};

    constexpr uint8_t BLUE = 26;
    constexpr uint8_t GREEN = 25;
    constexpr uint8_t RED = 33;
}

// --------------------------------------------------
// Pattern primitives
// --------------------------------------------------
//
// Every LED-visible state (emotion, display mode, or
// notification) is described as data: which primitive
// animation to run, which LEDs it touches, and a couple
// of tuning numbers (speed/period, peak intensity). The
// animation update loop is written once per primitive
// and shared by every state that uses it, so adding a
// new state never means adding a new switch statement
// for "how do I animate".

enum class LedPrimitive
{
    NONE,         // layer is inactive, nothing written
    SOLID,        // steady output, no animation
    BREATHE,      // smooth sine fade in/out
    PULSE,        // fast attack, slower decay single pulse, looping
    CHASE,        // single lit LED moves across a sequence
    BLINK_FAST    // hard on/off, short period (alerts)
};

// Which LED group a single layer targets. Each layer
// drives exactly one group; states that need more than
// one group active at once (e.g. dimmed whites plus a
// blinking accent color) combine two layers rather than
// inventing a new compound target.
enum class LedTarget
{
    WHITES,
    BLUE,
    GREEN,
    RED
};

struct LedPattern
{
    LedPrimitive primitive;
    LedTarget target;
    uint16_t periodMs;
    uint8_t peakDuty;
    uint8_t minDuty;

    LedPattern()
        : primitive(LedPrimitive::NONE),
          target(LedTarget::WHITES),
          periodMs(0),
          peakDuty(0),
          minDuty(0)
    {
    }

    LedPattern(
        LedPrimitive p,
        LedTarget t,
        uint16_t period,
        uint8_t peak,
        uint8_t min)
        : primitive(p),
          target(t),
          periodMs(period),
          peakDuty(peak),
          minDuty(min)
    {
    }
};

// A resolved LED state is one or two simultaneous layers
// (e.g. "whites dimmed steady" + "red blinking" for angry).
// Layer 2 is optional -- leave its primitive as NONE for
// states that only need one layer.
struct LedState
{
    LedPattern layer1;
    LedPattern layer2;
};

// --------------------------------------------------
// LEDManager
// --------------------------------------------------
//
// Mirrors the existing UI state (Emotion / DisplayMode /
// NotificationType, all already owned by DeskBuddyState,
// EmotionManager, and NotificationManager) onto the
// physical LEDs. LEDManager does not read touch input,
// does not own any UI state of its own, and does not
// decide what the current state *is* -- it is only ever
// told the current state once per loop and renders it.

class LEDManager
{
public:
    LEDManager();

    void begin();

    // Called once per loop with the same values main.cpp
    // already computed for rendering the OLED. This is the
    // single source of truth hand-off -- LEDManager never
    // re-derives UI state on its own.
    void setState(
        Emotion emotion,
        DisplayMode displayMode,
        bool hasNotification,
        NotificationType notificationType);

    void update();

private:
    // Resolved state currently being rendered (one or two
    // layers), plus the identity of the state that produced
    // it (so we only reset timing/animation on an actual
    // transition).
    LedState m_currentState;

    Emotion m_lastEmotion;
    DisplayMode m_lastDisplayMode;
    bool m_lastHasNotification;
    NotificationType m_lastNotificationType;

    bool m_hasState;

    unsigned long m_patternStartTime;

    // Lookup tables: state -> LedState. Implemented as plain
    // functions (not giant switch logic spread across the
    // class) so each table lives in exactly one place.
    static LedState stateForEmotion(Emotion emotion);
    static LedState stateForDisplayMode(DisplayMode displayMode);
    static LedState stateForNotification(NotificationType type);

    // Resolves which LedState should currently be active,
    // honoring the same priority order main.cpp uses for
    // rendering: notification > display mode > emotion.
    LedState resolveState(
        Emotion emotion,
        DisplayMode displayMode,
        bool hasNotification,
        NotificationType notificationType) const;

    bool isSameState(
        Emotion emotion,
        DisplayMode displayMode,
        bool hasNotification,
        NotificationType notificationType) const;

    // Renders a single layer. Dispatches to the matching
    // primitive renderer below; a layer with primitive NONE
    // is skipped entirely (the group it would have touched
    // is left to whatever the other layer wrote, or off).
    void renderLayer(const LedPattern& layer, unsigned long elapsed);

    // Primitive renderers. Each takes the elapsed time since
    // the pattern started and writes directly to the GPIOs
    // named by the layer's target.
    void renderSolid(const LedPattern& layer);
    void renderBreathe(const LedPattern& layer, unsigned long elapsed);
    void renderPulse(const LedPattern& layer, unsigned long elapsed);
    void renderChase(const LedPattern& layer, unsigned long elapsed);
    void renderBlinkFast(const LedPattern& layer, unsigned long elapsed);

    // Writes a single duty value to every GPIO in a target
    // group. CHASE is the only primitive that needs to
    // address individual white LEDs, so it bypasses this
    // and uses writeWhite() directly.
    void writeTarget(LedTarget target, uint8_t duty);

    // Low-level output helpers. All white LEDs and all
    // three status colors are PWM-capable, so every write
    // goes through ledcWrite; these wrappers exist purely
    // so the rest of the class never has to know which
    // GPIOs belong to which group.
    void writeWhites(uint8_t duty);
    void writeWhite(uint8_t index, uint8_t duty);
    void writeBlue(uint8_t duty);
    void writeGreen(uint8_t duty);
    void writeRed(uint8_t duty);
    void allOff();

    static constexpr uint16_t PWM_FREQUENCY_HZ = 5000;
    static constexpr uint8_t PWM_RESOLUTION_BITS = 8;
};