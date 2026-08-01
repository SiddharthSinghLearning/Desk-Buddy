#include "Animation/AnimationEngine.h"
#include <Arduino.h>
#include <math.h>

AnimationEngine::AnimationEngine()
    : m_eyeOpenness(1.0f),
      m_isBlinking(false),
      m_lastBlinkTime(0),
      m_blinkStartTime(0),
      m_nextBlinkDelay(random(2500, 6500)),
      m_currentEmotion(Emotion::IDLE),
      m_faceOffsetX(0),
      m_faceOffsetY(0),
      m_eyeOffsetX(0.0f),
      m_isLooking(false),
      m_lookStartTime(0),
      m_lastLookTime(0),
      m_nextLookDelay(random(4000, 8000)),
      m_targetLookDirection(0),
      m_currentIdle(IdleBehaviour::NONE),
      m_lastIdle(IdleBehaviour::NONE),
      m_idleStartTime(0),
      m_lastIdleTime(0),
      m_nextIdleDelay(random(8000, 15000)),
      m_bootFinished(false),
      m_bootPhase(BootPhase::INIT),
      m_bootStartTime(0),
      m_bootLineProgress(0.0f),
      m_bootEyeProgress(0.0f),
      m_bootFaceOffsetY(0)
{
    m_bootStartTime = millis();
}

void AnimationEngine::update()
{
    unsigned long now = millis();

    // ==========================
    // Boot Animation
    // ==========================

    if (!m_bootFinished)
    {
        unsigned long elapsed = now - m_bootStartTime;

        auto smooth = [](float t)
        {
            t = constrain(t, 0.0f, 1.0f);
            return t * t * (3.0f - 2.0f * t);
        };

        m_bootFaceOffsetY = 0;
        m_eyeOpenness = 1.0f;

        //--------------------------------------
        // Desk Buddy splash
        //--------------------------------------

        if (elapsed < 8000)
        {
            m_bootPhase = BootPhase::INIT;

            m_bootLineProgress = 0.0f;
            m_bootEyeProgress = 0.0f;
        }

        else
        {
            m_bootPhase = BootPhase::COMPLETE;

            m_bootLineProgress = 1.0f;
            m_bootEyeProgress = 1.0f;
            m_eyeOpenness = 1.0f;
            m_bootFaceOffsetY = 0;

            m_bootFinished = true;

            m_lastBlinkTime = millis();
            m_nextBlinkDelay = random(2500, 6500);
        }

        return;
    }

    // ==========================
    // Blink System
    // ==========================

    if (!m_isBlinking &&
        (now - m_lastBlinkTime >= m_nextBlinkDelay))
    {
        m_isBlinking = true;
        m_blinkStartTime = now;
        m_lastBlinkTime = now;
    }

    if (m_isBlinking)
    {
        unsigned long elapsed = now - m_blinkStartTime;

        if (elapsed <= 80)
        {
            m_eyeOpenness = 1.0f - (elapsed / 80.0f);
        }
        else if (elapsed <= 160)
        {
            m_eyeOpenness = (elapsed - 80) / 80.0f;
        }
        else
        {
            m_eyeOpenness = 1.0f;
            m_isBlinking = false;
            m_nextBlinkDelay = random(2500, 6500);
        }
    }

    // ==========================
    // Idle Behaviour System
    // ==========================

    if (m_currentIdle == IdleBehaviour::NONE)
    {
        // Waiting for the next idle behaviour to start.
        if (now - m_lastIdleTime >= m_nextIdleDelay)
        {
            m_currentIdle = pickIdleBehaviour();
            m_idleStartTime = now;
        }
    }
    else
    {
        updateIdleBehaviour(now);
    }

    // ==========================
    // Emotion Motion System
    // ==========================
    // Applied on top of idle offsets so idle and emotion
    // motion compose naturally.

    // Idle already wrote to m_faceOffsetX/Y via
    // updateIdleBehaviour(); emotion motion adds to that.
    // Reset to idle-contributed value each frame is handled
    // inside updateIdleBehaviour by setting the offset there.
    // Here we only add emotion delta if no idle is active.

    if (m_currentIdle == IdleBehaviour::NONE)
    {
        m_faceOffsetX = 0;
        m_faceOffsetY = 0;
    }

    switch (m_currentEmotion)
    {
    case Emotion::HAPPY:
        m_faceOffsetY += (int)(sin(now / 350.0f) * 1.5f);
        break;

    case Emotion::EXCITED:
        m_faceOffsetY += (int)(sin(now / 80.0f) * 3.0f);
        break;

    case Emotion::SAD:
        m_faceOffsetY += 2;
        break;

    case Emotion::SLEEPY:
        m_faceOffsetY += 4;
        // Slow down blink rate when sleepy.
        if (!m_isBlinking)
        {
            m_nextBlinkDelay =
                m_nextBlinkDelay > 8000UL ? m_nextBlinkDelay : 8000UL;
        }
        break;

    case Emotion::ANGRY:
        m_faceOffsetX += ((now / 50) % 2) ? 1 : -1;
        break;

    case Emotion::THINKING:
        m_faceOffsetY -= 1;
        break;

    case Emotion::SURPRISED:
        m_faceOffsetY -= 3;
        break;

    case Emotion::LOVE:
        m_faceOffsetX += (int)(sin(now / 600.0f) * 3.0f);
        break;

    case Emotion::IDLE:
    default:
        break;
    }
}

// --------------------------------------------------
// Idle behaviour update
// --------------------------------------------------

void AnimationEngine::updateIdleBehaviour(unsigned long now)
{
    float t = idleElapsed(now);

    switch (m_currentIdle)
    {
    case IdleBehaviour::LOOK_LEFT:
    {
        // Drift left over 600ms, hold 400ms, return 600ms.
        if (t < 0.6f)
        {
            m_faceOffsetX = -(int)(t / 0.6f * 4.0f);
            m_faceOffsetY = 0;
        }
        else if (t < 1.0f)
        {
            m_faceOffsetX = -4;
            m_faceOffsetY = 0;
        }
        else if (t < 1.6f)
        {
            m_faceOffsetX = -(int)((1.6f - t) / 0.6f * 4.0f);
            m_faceOffsetY = 0;
        }
        else
        {
            scheduleNextIdle();
        }
        break;
    }

    case IdleBehaviour::LOOK_RIGHT:
    {
        if (t < 0.6f)
        {
            m_faceOffsetX = (int)(t / 0.6f * 4.0f);
            m_faceOffsetY = 0;
        }
        else if (t < 1.0f)
        {
            m_faceOffsetX = 4;
            m_faceOffsetY = 0;
        }
        else if (t < 1.6f)
        {
            m_faceOffsetX = (int)((1.6f - t) / 0.6f * 4.0f);
            m_faceOffsetY = 0;
        }
        else
        {
            scheduleNextIdle();
        }
        break;
    }

    case IdleBehaviour::LOOK_UP:
    {
        if (t < 0.5f)
        {
            m_faceOffsetY = -(int)(t / 0.5f * 3.0f);
            m_faceOffsetX = 0;
        }
        else if (t < 0.9f)
        {
            m_faceOffsetY = -3;
            m_faceOffsetX = 0;
        }
        else if (t < 1.4f)
        {
            m_faceOffsetY = -(int)((1.4f - t) / 0.5f * 3.0f);
            m_faceOffsetX = 0;
        }
        else
        {
            scheduleNextIdle();
        }
        break;
    }

    case IdleBehaviour::LOOK_DOWN:
    {
        if (t < 0.5f)
        {
            m_faceOffsetY = (int)(t / 0.5f * 3.0f);
            m_faceOffsetX = 0;
        }
        else if (t < 0.9f)
        {
            m_faceOffsetY = 3;
            m_faceOffsetX = 0;
        }
        else if (t < 1.4f)
        {
            m_faceOffsetY = (int)((1.4f - t) / 0.5f * 3.0f);
            m_faceOffsetX = 0;
        }
        else
        {
            scheduleNextIdle();
        }
        break;
    }

    case IdleBehaviour::YAWN:
    {
        // Eyes slowly close (0-1.2s), hold closed (1.2-1.6s),
        // reopen slowly (1.6-3.0s). Face drifts down slightly.
        m_faceOffsetX = 0;

        if (t < 1.2f)
        {
            m_eyeOpenness = 1.0f - (t / 1.2f) * 0.9f;
            m_faceOffsetY = (int)(t / 1.2f * 3.0f);
        }
        else if (t < 1.6f)
        {
            m_eyeOpenness = 0.1f;
            m_faceOffsetY = 3;
        }
        else if (t < 3.0f)
        {
            float reopen = (t - 1.6f) / 1.4f;
            m_eyeOpenness = 0.1f + reopen * 0.9f;
            m_faceOffsetY = (int)((1.0f - reopen) * 3.0f);
        }
        else
        {
            m_eyeOpenness = 1.0f;
            // Suppress the blink system during yawn to avoid conflict.
            m_lastBlinkTime = millis();
            scheduleNextIdle();
        }
        break;
    }

    case IdleBehaviour::STRETCH:
    {
        // Face bobs up sharply (0-0.4s), holds (0.4-0.8s),
        // settles back (0.8-1.4s).
        m_faceOffsetX = 0;

        if (t < 0.4f)
        {
            m_faceOffsetY = -(int)(t / 0.4f * 4.0f);
        }
        else if (t < 0.8f)
        {
            m_faceOffsetY = -4;
        }
        else if (t < 1.4f)
        {
            m_faceOffsetY = -(int)((1.4f - t) / 0.6f * 4.0f);
        }
        else
        {
            scheduleNextIdle();
        }
        break;
    }

    case IdleBehaviour::BOUNCE:
    {
        // Quick double-bounce: 3 cycles of up/down over 1.2s.
        m_faceOffsetX = 0;
        m_faceOffsetY = -(int)(fabsf(sinf(t * 3.14159f * 3.0f)) * 3.0f);

        if (t >= 1.2f)
        {
            m_faceOffsetY = 0;
            scheduleNextIdle();
        }
        break;
    }

    case IdleBehaviour::DRIFT:
    {
        // Very slow sine drift left-right over 3s.
        m_faceOffsetY = 0;
        m_faceOffsetX = (int)(sinf(t * 3.14159f / 3.0f) * 2.0f);

        if (t >= 3.0f)
        {
            m_faceOffsetX = 0;
            scheduleNextIdle();
        }
        break;
    }

    case IdleBehaviour::NONE:
    case IdleBehaviour::BLINK:
    default:
        m_faceOffsetX = 0;
        m_faceOffsetY = 0;
        scheduleNextIdle();
        break;
    }
}

void AnimationEngine::scheduleNextIdle()
{
    m_lastIdle = m_currentIdle;
    m_currentIdle = IdleBehaviour::NONE;
    m_lastIdleTime = millis();
    m_nextIdleDelay = random(8000, 20000);

    // Reset offsets when behaviour ends cleanly.
    m_faceOffsetX = 0;
    m_faceOffsetY = 0;
}

float AnimationEngine::idleElapsed(unsigned long now) const
{
    return (float)(now - m_idleStartTime) / 1000.0f;
}

IdleBehaviour AnimationEngine::pickIdleBehaviour() const
{
    // Pool of available behaviours.
    static const IdleBehaviour pool[] = {
        IdleBehaviour::LOOK_LEFT,
        IdleBehaviour::LOOK_RIGHT,
        IdleBehaviour::LOOK_UP,
        IdleBehaviour::LOOK_DOWN,
        IdleBehaviour::YAWN,
        IdleBehaviour::STRETCH,
        IdleBehaviour::BOUNCE,
        IdleBehaviour::DRIFT};

    static constexpr uint8_t POOL_SIZE = 8;

    // Pick randomly, but retry once if we'd repeat the last one.
    uint8_t idx = (uint8_t)random(0, POOL_SIZE);

    if (pool[idx] == m_lastIdle && POOL_SIZE > 1)
    {
        idx = (idx + 1) % POOL_SIZE;
    }

    return pool[idx];
}

// --------------------------------------------------
// Accessors
// --------------------------------------------------

float AnimationEngine::getEyeOpenness() const
{
    return m_eyeOpenness;
}

int AnimationEngine::getFaceOffsetX() const
{
    return m_faceOffsetX;
}

int AnimationEngine::getFaceOffsetY() const
{
    return m_faceOffsetY;
}

void AnimationEngine::setCurrentEmotion(Emotion emotion)
{
    m_currentEmotion = emotion;
}

// Boot animation accessors

bool AnimationEngine::bootFinished() const
{
    return m_bootFinished;
}

BootPhase AnimationEngine::getBootPhase() const
{
    return m_bootPhase;
}

float AnimationEngine::getBootLineProgress() const
{
    return m_bootLineProgress;
}

float AnimationEngine::getBootEyeProgress() const
{
    return m_bootEyeProgress;
}

int AnimationEngine::getBootOffsetY() const
{
    return m_bootFaceOffsetY;
}