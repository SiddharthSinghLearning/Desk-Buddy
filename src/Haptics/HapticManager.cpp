#include "Haptics/HapticManager.h"

HapticManager::HapticManager(uint8_t pin)
    : m_pin(pin)
{
}

void HapticManager::begin()
{
    pinMode(m_pin, OUTPUT);
    digitalWrite(m_pin, LOW);
}

void HapticManager::setMotor(bool on)
{
    m_motorOn = on;
    digitalWrite(m_pin, on);
}

void HapticManager::play(HapticPattern pattern)
{
    m_pattern = pattern;

    m_step = 0;
    m_running = true;
    m_lastTime = millis();

    setMotor(true);
}

void HapticManager::stop()
{
    setMotor(false);

    m_running = false;
    m_pattern = HapticPattern::NONE;
}

bool HapticManager::isBusy() const
{
    return m_running;
}

void HapticManager::update()
{
    if (!m_running)
        return;

    unsigned long now = millis();

    switch (m_pattern)
    {
        case HapticPattern::SINGLE_TAP:

            if (now - m_lastTime >= 75)
                stop();

            break;

        case HapticPattern::DOUBLE_TAP:

            switch (m_step)
            {
                case 0:

                    if (now - m_lastTime >= 100)
                    {
                        setMotor(false);
                        m_step++;
                        m_lastTime = now;
                    }

                    break;

                case 1:

                    if (now - m_lastTime >= 50)
                    {
                        setMotor(true);
                        m_step++;
                        m_lastTime = now;
                    }

                    break;

                case 2:

                    if (now - m_lastTime >= 100)
                        stop();

                    break;
            }

            break;

        case HapticPattern::TRIPLE_TAP:

            switch (m_step)
            {
                case 0:

                    if (now - m_lastTime >= 100)
                    {
                        setMotor(false);
                        m_step++;
                        m_lastTime = now;
                    }

                    break;

                case 1:

                    if (now - m_lastTime >= 50)
                    {
                        setMotor(true);
                        m_step++;
                        m_lastTime = now;
                    }

                    break;

                case 2:

                    if (now - m_lastTime >= 100)
                    {
                        setMotor(false);
                        m_step++;
                        m_lastTime = now;
                    }

                    break;

                case 3:

                    if (now - m_lastTime >= 50)
                    {
                        setMotor(true);
                        m_step++;
                        m_lastTime = now;
                    }

                    break;

                case 4:

                    if (now - m_lastTime >= 100)
                        stop();

                    break;
            }

            break;

        case HapticPattern::LONG_PRESS:

            if (now - m_lastTime >= 150)
                stop();

            break;

        case HapticPattern::VERY_LONG_PRESS:

            if (now - m_lastTime >= 350)
                stop();

            break;

        default:

            stop();
            break;
    }
}