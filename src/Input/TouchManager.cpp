#include "Input/TouchManager.h"

TouchManager::TouchManager(uint8_t touchPin)
    : _touchPin(touchPin),
      _tapCount(0),
      _lastReleaseTime(0),
      _currentState(false),
      _lastReading(false),
      _lastDebounceTime(0),
      _gesture(GestureType::NONE),
      _touchStartTime(0)
{
}

void TouchManager::begin()
{
    pinMode(_touchPin, INPUT);

    _currentState = false;
    _lastReading = false;
}

void TouchManager::update()
{
    bool reading = digitalRead(_touchPin);

    if (reading != _lastReading)
    {
        _lastDebounceTime = millis();
    }

    if ((millis() - _lastDebounceTime) > DEBOUNCE_TIME)
    {
        if (reading != _currentState)
        {
            _currentState = reading;

            // -------------------------
            // Touch Started
            // -------------------------

            if (_currentState)
            {
                _touchStartTime = millis();
            }

            // -------------------------
            // Touch Released
            // -------------------------

            else
            {
                unsigned long pressTime =
                    millis() - _touchStartTime;

                // -------------------------
                // Very Long Press
                // -------------------------

                if (pressTime >= VERY_LONG_PRESS_TIME)
                {
                    _gesture = GestureType::VERY_LONG_PRESS;
                }

                // -------------------------
                // Long Press
                // -------------------------

                else if (pressTime >= LONG_PRESS_TIME)
                {
                    _gesture = GestureType::LONG_PRESS;
                }

                // -------------------------
                // Tap Candidate
                // -------------------------

                else if (pressTime < TAP_MAX_DURATION)
                {
                    _tapCount++;
                    _lastReleaseTime = millis();
                }
            }
        }
    }

    // -------------------------
    // Decide Tap Gesture
    // -------------------------

    if (_tapCount > 0)
    {
        if (millis() - _lastReleaseTime >
            MULTITAP_WINDOW)
        {
            switch (_tapCount)
            {
            case 1:
                _gesture = GestureType::SINGLE_TAP;
                break;

            case 2:
                _gesture = GestureType::DOUBLE_TAP;
                break;

            case 3:
                _gesture = GestureType::TRIPLE_TAP;
                break;

            case 4:
                _gesture = GestureType::QUAD_TAP;
                break;

            case 5:
                _gesture = GestureType::PENTA_TAP;
                break;

            default:
                // Ignore 5+ taps
                break;
            }

            _tapCount = 0;
        }
    }

    _lastReading = reading;
}

bool TouchManager::isTouched() const
{
    return _currentState;
}

GestureType TouchManager::getGesture()
{
    GestureType result = _gesture;

    _gesture = GestureType::NONE;

    return result;
}