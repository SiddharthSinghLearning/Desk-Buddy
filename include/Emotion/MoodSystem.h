#pragma once

#include <Arduino.h>

class MoodSystem
{
public:
    MoodSystem();

    void update();

    int getHappiness() const;
    int getEnergy() const;
    int getSleepiness() const;
    int getFrustration() const;

    void addHappiness(int amount);
    void addEnergy(int amount);
    void addSleepiness(int amount);
    void addFrustration(int amount);

private:
    int _happiness;
    int _energy;
    int _sleepiness;
    int _frustration;

    unsigned long _lastDecayTime;

    int clampValue(int value);
};