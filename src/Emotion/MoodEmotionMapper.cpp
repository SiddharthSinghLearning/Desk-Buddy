#include "Emotion/MoodEmotionMapper.h"

void MoodEmotionMapper::setPersonalityBias(
    float happinessLean,
    float energyLean)
{
    m_happinessLean = happinessLean;
    m_energyLean = energyLean;
}

Emotion MoodEmotionMapper::determineEmotion(
    const MoodSystem &moodSystem) const
{
    float happiness =
        moodSystem.getHappiness() / 100.0f;

    float energy =
        moodSystem.getEnergy() / 100.0f;

    happiness += m_happinessLean;
    energy += m_energyLean;

    happiness = constrain(happiness, 0.0f, 1.0f);
    energy = constrain(energy, 0.0f, 1.0f);

    float sleepiness =
        moodSystem.getSleepiness() / 100.0f;

    float frustration =
        moodSystem.getFrustration() / 100.0f;

    float lowHappiness =
        1.0f - happiness;

    float lowEnergy =
        1.0f - energy;

    float alertness =
        1.0f - sleepiness;

    // --------------------------------------------------
    // IDLE
    // --------------------------------------------------

    float idleScore;

    {
        float deviation =
            fabsf(happiness - 0.5f) +
            fabsf(energy - 0.5f) +
            fabsf(sleepiness - 0.5f) +
            frustration;

        idleScore =
            max(
                0.0f,
                1.0f - (deviation / 2.0f));
    }

    // --------------------------------------------------
    // HAPPY
    // --------------------------------------------------

    float happyScore =
        (happiness * 0.60f) +
        (energy * 0.25f) +
        (alertness * 0.15f);

    // --------------------------------------------------
    // EXCITED
    // --------------------------------------------------

    float excitedScore =
        (happiness * 0.35f) +
        (energy * 0.50f) +
        (alertness * 0.15f);

    // --------------------------------------------------
    // SAD
    // --------------------------------------------------

    float sadScore =
        (lowHappiness * 0.50f) +
        (lowEnergy * 0.30f) +
        (sleepiness * 0.20f);

    // --------------------------------------------------
    // ANGRY
    // --------------------------------------------------

    float angryScore =
        (frustration * 0.50f) +
        (lowHappiness * 0.25f) +
        (energy * 0.15f) +
        (sleepiness * 0.10f);

    // --------------------------------------------------
    // SLEEPY
    // --------------------------------------------------

    float sleepyScore =
        (sleepiness * 0.70f) +
        (lowEnergy * 0.30f);

    // --------------------------------------------------
    // Soft Suppressors
    // --------------------------------------------------

    if (sleepyScore > 0.75f)
    {
        float strength =
            (sleepyScore - 0.75f) / 0.25f;

        happyScore -= 0.15f * strength;
        excitedScore -= 0.15f * strength;
    }

    if (angryScore > 0.70f)
    {
        float strength =
            (angryScore - 0.70f) / 0.30f;

        happyScore -= 0.10f * strength;
    }

    happyScore =
        constrain(happyScore, 0.0f, 1.0f);

    excitedScore =
        constrain(excitedScore, 0.0f, 1.0f);

    sadScore =
        constrain(sadScore, 0.0f, 1.0f);

    angryScore =
        constrain(angryScore, 0.0f, 1.0f);

    sleepyScore =
        constrain(sleepyScore, 0.0f, 1.0f);

    idleScore =
        constrain(idleScore, 0.0f, 1.0f);

    // --------------------------------------------------
    // Winner Selection
    // --------------------------------------------------

    Emotion winner =
        Emotion::IDLE;

    float highest =
        idleScore;

    if (happyScore > highest)
    {
        highest = happyScore;
        winner = Emotion::HAPPY;
    }

    if (excitedScore > highest)
    {
        highest = excitedScore;
        winner = Emotion::EXCITED;
    }

    if (sadScore > highest)
    {
        highest = sadScore;
        winner = Emotion::SAD;
    }

    if (angryScore > highest)
    {
        highest = angryScore;
        winner = Emotion::ANGRY;
    }

    if (sleepyScore > highest)
    {
        highest = sleepyScore;
        winner = Emotion::SLEEPY;
    }

    // --------------------------------------------------
    // DEBUG
    // --------------------------------------------------

    static unsigned long lastScorePrint = 0;

    if (moodSystem.getFrustration() >= 80 &&
        millis() - lastScorePrint >= 3000)
    {
        lastScorePrint = millis();

        Serial.print("Scores -> ");

        Serial.print("Idle:");
        Serial.print(idleScore, 2);

        Serial.print(" Happy:");
        Serial.print(happyScore, 2);

        Serial.print(" Excited:");
        Serial.print(excitedScore, 2);

        Serial.print(" Sad:");
        Serial.print(sadScore, 2);

        Serial.print(" Angry:");
        Serial.print(angryScore, 2);

        Serial.print(" Sleepy:");
        Serial.println(sleepyScore, 2);
    }

    return winner;
}