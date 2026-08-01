#pragma once

#include "Emotion/EmotionManager.h"

// --------------------------------------------------
// Idle behaviours
// --------------------------------------------------

enum class IdleBehaviour
{
    NONE,
    BLINK, // already handled in blink system, skip in idle
    LOOK_LEFT,
    LOOK_RIGHT,
    LOOK_UP,
    LOOK_DOWN,
    YAWN,    // slow close then reopen eyes, face drifts down
    STRETCH, // face offset bobs up then settles
    BOUNCE,  // quick repeated vertical bounce
    DRIFT    // subtle slow horizontal drift
};

enum class BootPhase
{
    INIT,
    FACE,
    COMPLETE
};

class AnimationEngine
{
public:
    AnimationEngine();

    void update();

    float getEyeOpenness() const;
    int getFaceOffsetX() const;
    int getFaceOffsetY() const;

    void setCurrentEmotion(Emotion emotion);

    bool bootFinished() const;
    BootPhase getBootPhase() const;

    float getBootLineProgress() const;
    float getBootEyeProgress() const;
    int getBootOffsetY() const;

private:
    // Blink
    float m_eyeOpenness;
    bool m_isBlinking;
    unsigned long m_lastBlinkTime;
    unsigned long m_blinkStartTime;
    unsigned long m_nextBlinkDelay;

    // Emotion motion
    Emotion m_currentEmotion;
    int m_faceOffsetX;
    int m_faceOffsetY;

    // Eye look
    float m_eyeOffsetX;
    bool m_isLooking;
    unsigned long m_lookStartTime;
    unsigned long m_lastLookTime;
    unsigned long m_nextLookDelay;
    int m_targetLookDirection;

    // Idle behaviour system
    IdleBehaviour m_currentIdle;
    IdleBehaviour m_lastIdle; // anti-repeat: don't play same twice in a row
    unsigned long m_idleStartTime;
    unsigned long m_lastIdleTime;
    unsigned long m_nextIdleDelay;

    // Boot animation

    bool m_bootFinished;
    BootPhase m_bootPhase;
    unsigned long m_bootStartTime;

    float m_bootLineProgress;
    float m_bootEyeProgress;

    int m_bootFaceOffsetY;

    // Idle helpers
    void scheduleNextIdle();
    void updateIdleBehaviour(unsigned long now);
    float idleElapsed(unsigned long now) const;

    // Returns an idle behaviour chosen randomly from the
    // available set, excluding the last one played to avoid
    // immediate repeats.
    IdleBehaviour pickIdleBehaviour() const;
};