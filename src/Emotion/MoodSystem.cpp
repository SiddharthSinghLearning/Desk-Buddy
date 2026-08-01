#include "Emotion/MoodSystem.h"

MoodSystem::MoodSystem()
    : _happiness(50),
      _energy(50),
      _sleepiness(50),
      _frustration(0),
      _lastDecayTime(0)
{
}

void MoodSystem::update()
{
    if (millis() - _lastDecayTime >= 60000)
    {
        _lastDecayTime = millis();

        _happiness = clampValue(_happiness - 1);
        _energy = clampValue(_energy - 1);
        _sleepiness = clampValue(_sleepiness + 1);

        // Frustration naturally fades over time
        if (_sleepiness > 75)
        {
            _frustration =
                clampValue(_frustration + 1);
        }
        else
        {
            _frustration =
                clampValue(_frustration - 1);
        }
    }
}

int MoodSystem::getHappiness() const
{
    return _happiness;
}

int MoodSystem::getEnergy() const
{
    return _energy;
}

int MoodSystem::getSleepiness() const
{
    return _sleepiness;
}

int MoodSystem::getFrustration() const
{
    return _frustration;
}

void MoodSystem::addHappiness(int amount)
{
    _happiness = clampValue(_happiness + amount);
}

void MoodSystem::addEnergy(int amount)
{
    _energy = clampValue(_energy + amount);
}

void MoodSystem::addSleepiness(int amount)
{
    _sleepiness = clampValue(_sleepiness + amount);
}

void MoodSystem::addFrustration(int amount)
{
    _frustration = clampValue(_frustration + amount);
}

int MoodSystem::clampValue(int value)
{
    if (value < 0)
        return 0;

    if (value > 100)
        return 100;

    return value;
}