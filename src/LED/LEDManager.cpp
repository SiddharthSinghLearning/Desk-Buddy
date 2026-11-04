#include "LED/LEDManager.h"

// --------------------------------------------------
// ledc compatibility shim
// --------------------------------------------------
//
// arduino-esp32 core 3.x exposes the simplified pin-based
// API (ledcAttach(pin, freq, res) / ledcWrite(pin, duty)).
// Core 2.x only has the channel-based API
// (ledcSetup(channel, freq, res) + ledcAttachPin(pin, channel)
// / ledcWrite(channel, duty)). Detecting via nested #ifdef
// (rather than one #if with && across defined()/macro-call
// expressions) keeps this file compiling correctly either
// way without depending on which core happens to be
// installed -- some preprocessors will still try to expand
// a function-like macro used in a comparison even when the
// surrounding && would short-circuit it, so the checks are
// kept fully separate here.
#define LEDMGR_USE_PIN_API 0

#ifdef ESP_ARDUINO_VERSION_VAL
#ifdef ESP_ARDUINO_VERSION
#if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
#undef LEDMGR_USE_PIN_API
#define LEDMGR_USE_PIN_API 1
#endif
#endif
#endif

#if !LEDMGR_USE_PIN_API
namespace
{
    // Fixed channel assignment for the legacy API. Five
    // whites + three status colors = 8 of the 16 available
    // LEDC channels.
    constexpr uint8_t CHANNEL_WHITE[LedPins::WHITE_COUNT] = {0, 1, 2, 3, 4};
    constexpr uint8_t CHANNEL_BLUE = 5;
    constexpr uint8_t CHANNEL_GREEN = 6;
    constexpr uint8_t CHANNEL_RED = 7;

    uint8_t channelForPin(uint8_t pin)
    {
        for (uint8_t i = 0; i < LedPins::WHITE_COUNT; i++)
        {
            if (LedPins::WHITE[i] == pin)
            {
                return CHANNEL_WHITE[i];
            }
        }

        if (pin == LedPins::BLUE)
            return CHANNEL_BLUE;
        if (pin == LedPins::GREEN)
            return CHANNEL_GREEN;

        return CHANNEL_RED;
    }
}
#endif

namespace
{
    void ledSetup(uint8_t pin, uint16_t freq, uint8_t resolutionBits)
    {
#if LEDMGR_USE_PIN_API
        ledcAttach(pin, freq, resolutionBits);
#else
        uint8_t channel = channelForPin(pin);
        ledcSetup(channel, freq, resolutionBits);
        ledcAttachPin(pin, channel);
#endif
    }

    void ledWrite(uint8_t pin, uint8_t duty)
    {
#if LEDMGR_USE_PIN_API
        ledcWrite(pin, duty);
#else
        ledcWrite(channelForPin(pin), duty);
#endif
    }
}

// --------------------------------------------------
// Construction / setup
// --------------------------------------------------

LEDManager::LEDManager()
    : m_currentState{},
      m_lastEmotion(Emotion::IDLE),
      m_lastDisplayMode(DisplayMode::FACE),
      m_lastHasNotification(false),
      m_lastNotificationType(NotificationType::NONE),
      m_hasState(false),
      m_patternStartTime(0)
{
}

void LEDManager::begin()
{
    for (uint8_t i = 0; i < LedPins::WHITE_COUNT; i++)
    {
        ledSetup(LedPins::WHITE[i], PWM_FREQUENCY_HZ, PWM_RESOLUTION_BITS);
    }

    ledSetup(LedPins::BLUE, PWM_FREQUENCY_HZ, PWM_RESOLUTION_BITS);
    ledSetup(LedPins::GREEN, PWM_FREQUENCY_HZ, PWM_RESOLUTION_BITS);
    ledSetup(LedPins::RED, PWM_FREQUENCY_HZ, PWM_RESOLUTION_BITS);

    allOff();
}

// --------------------------------------------------
// State hand-off
// --------------------------------------------------

bool LEDManager::isSameState(
    Emotion emotion,
    DisplayMode displayMode,
    bool hasNotification,
    NotificationType notificationType) const
{
    return m_hasState &&
           m_lastEmotion == emotion &&
           m_lastDisplayMode == displayMode &&
           m_lastHasNotification == hasNotification &&
           m_lastNotificationType == notificationType;
}

void LEDManager::setState(
    Emotion emotion,
    DisplayMode displayMode,
    bool hasNotification,
    NotificationType notificationType)
{
    if (isSameState(emotion, displayMode, hasNotification, notificationType))
    {
        return;
    }

    m_currentState = resolveState(
        emotion,
        displayMode,
        hasNotification,
        notificationType);

    m_lastEmotion = emotion;
    m_lastDisplayMode = displayMode;
    m_lastHasNotification = hasNotification;
    m_lastNotificationType = notificationType;

    m_hasState = true;
    m_patternStartTime = millis();

    // Clear immediately on transition so the previous
    // state's LEDs never linger into the new one.
    allOff();
}

LedState LEDManager::resolveState(
    Emotion emotion,
    DisplayMode displayMode,
    bool hasNotification,
    NotificationType notificationType) const
{
    // Same priority order main.cpp uses when choosing what
    // to draw on the OLED: notification, then display mode,
    // then the resting face/emotion.
    if (hasNotification)
    {
        return stateForNotification(notificationType);
    }

    if (displayMode == DisplayMode::TIME || displayMode == DisplayMode::WEATHER)
    {
        return stateForDisplayMode(displayMode);
    }

    return stateForEmotion(emotion);
}

// --------------------------------------------------
// State -> LedState tables
// --------------------------------------------------

LedState LEDManager::stateForEmotion(Emotion emotion)
{
    switch (emotion)
    {
    case Emotion::IDLE:
    {
        // Halo: slow breathing glow rather than a flat
        // steady value, so resting state still feels alive.
        LedState s;
        s.layer1 = {LedPrimitive::BREATHE, LedTarget::WHITES, 3000, 90, 20};
        return s;
    }

    case Emotion::HAPPY:
    {
        // Gentle breathing, matches the slow bob in AnimationEngine.
        LedState s;
        s.layer1 = {LedPrimitive::BREATHE, LedTarget::WHITES, 1400, 220, 30};
        return s;
    }

    case Emotion::EXCITED:
    {
        // Fast breathing -- energetic, matches the quick bob.
        LedState s;
        s.layer1 = {LedPrimitive::BREATHE, LedTarget::WHITES, 350, 255, 60};
        return s;
    }

    case Emotion::SAD:
    {
        // Dim, slow white breathing. Kept off blue now
        // that blue is reserved for TIME/WEATHER ambient
        // mode, so SAD doesn't read as "info screen".
        LedState s;
        s.layer1 = {LedPrimitive::BREATHE, LedTarget::WHITES, 2600, 60, 5};
        return s;
    }

    case Emotion::ANGRY:
    {
        // Red blinking accent, whites dimmed steady
        // underneath (not off) so the deskBuddy still reads
        // as "present", just upset.
        LedState s;
        s.layer1 = {LedPrimitive::SOLID, LedTarget::WHITES, 0, 35, 0};
        s.layer2 = {LedPrimitive::BLINK_FAST, LedTarget::RED, 220, 255, 0};
        return s;
    }

    case Emotion::SLEEPY:
    {
        // Very slow breathing, low ceiling.
        LedState s;
        s.layer1 = {LedPrimitive::BREATHE, LedTarget::WHITES, 3200, 70, 5};
        return s;
    }

    case Emotion::THINKING:
    {
        // Chase across the whites -- visibly "processing".
        LedState s;
        s.layer1 = {LedPrimitive::CHASE, LedTarget::WHITES, 900, 220, 15};
        return s;
    }

    case Emotion::SURPRISED:
    {
        // Single sharp pulse, repeating, whites only.
        LedState s;
        s.layer1 = {LedPrimitive::PULSE, LedTarget::WHITES, 500, 255, 0};
        return s;
    }

    case Emotion::LOVE:
    {
        // Low, slow breathing on both whites and red
        // together -- warm heartbeat feel.
        LedState s;
        s.layer1 = {LedPrimitive::BREATHE, LedTarget::WHITES, 1800, 120, 20};
        s.layer2 = {LedPrimitive::BREATHE, LedTarget::RED, 1800, 120, 20};
        return s;
    }

    default:
    {
        LedState s;
        s.layer1 = {LedPrimitive::SOLID, LedTarget::WHITES, 0, 40, 0};
        return s;
    }
    }
}

LedState LEDManager::stateForDisplayMode(DisplayMode displayMode)
{
    switch (displayMode)
    {
    case DisplayMode::TIME:
    case DisplayMode::WEATHER:
    {
        // Identical on purpose: both mean "showing an
        // info screen, not the face". Whites dim steady,
        // blue breathing as the ambient accent.
        LedState s;
        s.layer1 = {LedPrimitive::SOLID, LedTarget::WHITES, 0, 30, 0};
        s.layer2 = {LedPrimitive::BREATHE, LedTarget::BLUE, 2000, 150, 10};
        return s;
    }

    case DisplayMode::FACE:
    default:
    {
        LedState s;
        s.layer1 = {LedPrimitive::SOLID, LedTarget::WHITES, 0, 40, 0};
        return s;
    }
    }
}

LedState LEDManager::stateForNotification(NotificationType type)
{
    switch (type)
    {
    case NotificationType::CALL:
    {
        // Most urgent -- fast blink on red, whites dimmed
        // underneath, same "something is happening"
        // language as ANGRY.
        LedState s;
        s.layer1 = {LedPrimitive::SOLID, LedTarget::WHITES, 0, 35, 0};
        s.layer2 = {LedPrimitive::BLINK_FAST, LedTarget::RED, 300, 255, 0};
        return s;
    }

    case NotificationType::MESSAGE:
    {
        // Medium urgency -- pulsing blue, whites dimmed.
        LedState s;
        s.layer1 = {LedPrimitive::SOLID, LedTarget::WHITES, 0, 35, 0};
        s.layer2 = {LedPrimitive::PULSE, LedTarget::BLUE, 700, 255, 0};
        return s;
    }

    case NotificationType::NOTIFICATION:
    {
        // Lowest urgency -- gentle green breathing, whites dimmed.
        LedState s;
        s.layer1 = {LedPrimitive::SOLID, LedTarget::WHITES, 0, 35, 0};
        s.layer2 = {LedPrimitive::BREATHE, LedTarget::GREEN, 1600, 180, 10};
        return s;
    }

    case NotificationType::NONE:
    default:
    {
        LedState s;
        s.layer1 = {LedPrimitive::SOLID, LedTarget::WHITES, 0, 0, 0};
        return s;
    }
    }
}

// --------------------------------------------------
// Per-loop update
// --------------------------------------------------

void LEDManager::update()
{
    if (!m_hasState)
    {
        return;
    }

    unsigned long elapsed = millis() - m_patternStartTime;

    renderLayer(m_currentState.layer1, elapsed);
    renderLayer(m_currentState.layer2, elapsed);
}

void LEDManager::renderLayer(const LedPattern &layer, unsigned long elapsed)
{
    switch (layer.primitive)
    {
    case LedPrimitive::NONE:
        break;

    case LedPrimitive::SOLID:
        renderSolid(layer);
        break;

    case LedPrimitive::BREATHE:
        renderBreathe(layer, elapsed);
        break;

    case LedPrimitive::PULSE:
        renderPulse(layer, elapsed);
        break;

    case LedPrimitive::CHASE:
        renderChase(layer, elapsed);
        break;

    case LedPrimitive::BLINK_FAST:
        renderBlinkFast(layer, elapsed);
        break;
    }
}

// --------------------------------------------------
// Primitive renderers
// --------------------------------------------------

void LEDManager::renderSolid(const LedPattern &layer)
{
    writeTarget(layer.target, layer.peakDuty);
}

void LEDManager::renderBreathe(const LedPattern &layer, unsigned long elapsed)
{
    float phase = (float)(elapsed % layer.periodMs) / (float)layer.periodMs;

    // 0..1..0 triangle-shaped via sine, so the brightness
    // eases in and out instead of ramping linearly.
    float wave = (sinf(phase * 2.0f * PI - (PI / 2.0f)) + 1.0f) / 2.0f;

    uint8_t duty = layer.minDuty +
                   (uint8_t)(wave * (float)(layer.peakDuty - layer.minDuty));

    writeTarget(layer.target, duty);
}

void LEDManager::renderPulse(const LedPattern &layer, unsigned long elapsed)
{
    unsigned long cycle = elapsed % layer.periodMs;

    // Fast attack (first 20% of the period), slower decay
    // for the remainder -- a sharper "pulse" feel than a
    // symmetric breathe.
    unsigned long attackMs = layer.periodMs / 5;

    uint8_t duty;

    if (cycle < attackMs)
    {
        duty = (uint8_t)(((float)cycle / (float)attackMs) * layer.peakDuty);
    }
    else
    {
        unsigned long decayElapsed = cycle - attackMs;
        unsigned long decayMs = layer.periodMs - attackMs;

        float decayPhase = (float)decayElapsed / (float)decayMs;

        duty = (uint8_t)(layer.peakDuty * (1.0f - decayPhase));
    }

    writeTarget(layer.target, duty);
}

void LEDManager::renderChase(const LedPattern &layer, unsigned long elapsed)
{
    // periodMs is the time for the chase to cross every
    // white LED once. CHASE only makes sense on the WHITES
    // target; other targets are single GPIOs with nothing
    // to chase across.
    unsigned long stepMs = layer.periodMs / LedPins::WHITE_COUNT;

    if (stepMs == 0)
    {
        stepMs = 1;
    }

    uint8_t activeIndex = (uint8_t)((elapsed / stepMs) % LedPins::WHITE_COUNT);

    for (uint8_t i = 0; i < LedPins::WHITE_COUNT; i++)
    {
        writeWhite(i, (i == activeIndex) ? layer.peakDuty : layer.minDuty);
    }
}

void LEDManager::renderBlinkFast(const LedPattern &layer, unsigned long elapsed)
{
    bool on = (elapsed % layer.periodMs) < (layer.periodMs / 2);

    uint8_t duty = on ? layer.peakDuty : layer.minDuty;

    writeTarget(layer.target, duty);
}

// --------------------------------------------------
// Low-level output
// --------------------------------------------------

void LEDManager::writeTarget(LedTarget target, uint8_t duty)
{
    switch (target)
    {
    case LedTarget::WHITES:
        writeWhites(duty);
        break;

    case LedTarget::BLUE:
        writeBlue(duty);
        break;

    case LedTarget::GREEN:
        writeGreen(duty);
        break;

    case LedTarget::RED:
        writeRed(duty);
        break;
    }
}

void LEDManager::writeWhites(uint8_t duty)
{
    for (uint8_t i = 0; i < LedPins::WHITE_COUNT; i++)
    {
        ledWrite(LedPins::WHITE[i], duty);
    }
}

void LEDManager::writeWhite(uint8_t index, uint8_t duty)
{
    if (index >= LedPins::WHITE_COUNT)
    {
        return;
    }

    ledWrite(LedPins::WHITE[index], duty);
}

void LEDManager::writeBlue(uint8_t duty)
{
    ledWrite(LedPins::BLUE, duty);
}

void LEDManager::writeGreen(uint8_t duty)
{
    ledWrite(LedPins::GREEN, duty);
}

void LEDManager::writeRed(uint8_t duty)
{
    ledWrite(LedPins::RED, duty);
}

void LEDManager::allOff()
{
    writeWhites(0);
    writeBlue(0);
    writeGreen(0);
    writeRed(0);
}