#pragma once

#include <Arduino.h>

enum class GestureType
{
    NONE,
    SINGLE_TAP,
    DOUBLE_TAP,
    TRIPLE_TAP,
    QUAD_TAP,
    PENTA_TAP,
    LONG_PRESS,
    VERY_LONG_PRESS
};

class TouchManager
{
public:
    TouchManager(uint8_t touchPin);

    void begin();
    void update();

    bool isTouched() const;
    GestureType getGesture();

private:
    uint8_t _touchPin;

    uint8_t _tapCount;

    unsigned long _lastReleaseTime;


    bool _currentState;
    bool _lastReading;

    unsigned long _lastDebounceTime;
    GestureType _gesture;

    unsigned long _touchStartTime;

    static const unsigned long DEBOUNCE_TIME = 20;
    static const unsigned long TAP_MAX_DURATION = 500;
    static const unsigned long MULTITAP_WINDOW = 900;

    static const unsigned long LONG_PRESS_TIME = 1500;
    static const unsigned long VERY_LONG_PRESS_TIME = 4000;
};