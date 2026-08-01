#pragma once

#include <Arduino.h>

enum class HapticPattern
{
    NONE,

    SINGLE_TAP,
    DOUBLE_TAP,
    TRIPLE_TAP,
    LONG_PRESS,
    VERY_LONG_PRESS
};

class HapticManager
{
public:

    explicit HapticManager(uint8_t pin);

    void begin();

    void update();

    void play(HapticPattern pattern);

    void stop();

    bool isBusy() const;

private:

    void setMotor(bool on);

    uint8_t m_pin;

    HapticPattern m_pattern = HapticPattern::NONE;

    bool m_running = false;
    bool m_motorOn = false;

    uint8_t m_step = 0;

    unsigned long m_lastTime = 0;
};