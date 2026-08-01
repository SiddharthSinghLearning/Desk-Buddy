#include "Buzzer/BuzzerManager.h"

// --------------------------------------------------
// ledc compatibility shim (same pattern as LEDManager)
// --------------------------------------------------

#define BUZZERMGR_USE_PIN_API 0

#ifdef ESP_ARDUINO_VERSION_VAL
    #ifdef ESP_ARDUINO_VERSION
        #if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
            #undef BUZZERMGR_USE_PIN_API
            #define BUZZERMGR_USE_PIN_API 1
        #endif
    #endif
#endif

namespace
{
    void buzzerSetup(uint8_t pin, uint32_t freq, uint8_t res)
    {
#if BUZZERMGR_USE_PIN_API
        ledcAttach(pin, freq, res);
#else
        ledcSetup(8, freq, res);
        ledcAttachPin(pin, 8);
#endif
    }

    void buzzerTone(uint8_t pin, uint32_t freq)
    {
#if BUZZERMGR_USE_PIN_API
        ledcWriteTone(pin, freq);
#else
        ledcWriteTone(8, freq);
#endif
    }

    void buzzerSilence(uint8_t pin)
    {
#if BUZZERMGR_USE_PIN_API
        ledcWriteTone(pin, 0);
#else
        ledcWriteTone(8, 0);
#endif
    }
}

// --------------------------------------------------
// Note frequency constants (Hz)
// --------------------------------------------------

namespace Note
{
    constexpr uint16_t REST = 0;
    constexpr uint16_t C4  = 262;
    constexpr uint16_t E4  = 330;
    constexpr uint16_t F4  = 349;
    constexpr uint16_t G4  = 392;
    constexpr uint16_t A4  = 440;
    constexpr uint16_t C5  = 523;
    constexpr uint16_t E5  = 659;
    constexpr uint16_t F5  = 698;
    constexpr uint16_t G5  = 784;
    constexpr uint16_t A5  = 880;
    constexpr uint16_t C6  = 1047;
    constexpr uint16_t E6  = 1319;
    constexpr uint16_t G6  = 1568;
}

// --------------------------------------------------
// Construction / setup
// --------------------------------------------------

BuzzerManager::BuzzerManager()
    : m_noteCount(0),
      m_currentNote(0),
      m_playing(false),
      m_looping(false),
      m_noteStartTime(0)
{
}

void BuzzerManager::begin()
{
    buzzerSetup(BuzzerPin::PIN, 2000, PWM_RESOLUTION);
    silence();
}

// --------------------------------------------------
// Trigger: emotion changed
// --------------------------------------------------

void BuzzerManager::playEmotionSound(Emotion emotion)
{
    switch (emotion)
    {
        case Emotion::IDLE:
        {
            // Silence -- resting state needs no acknowledgment.
            stopNotification();
            return;
        }

        case Emotion::HAPPY:
        {
            // Short rising two-tone chirp.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::C5, 80),
                BuzzerNote(Note::E5, 80)
            };
            play(seq, 2);
            break;
        }

        case Emotion::EXCITED:
        {
            // Fast three-note ascending burst.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::C5, 60),
                BuzzerNote(Note::E5, 60),
                BuzzerNote(Note::G5, 80)
            };
            play(seq, 3);
            break;
        }

        case Emotion::SAD:
        {
            // Slow descending two-note drop.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::A4, 180),
                BuzzerNote(Note::F4, 220)
            };
            play(seq, 2);
            break;
        }

        case Emotion::ANGRY:
        {
            // Low harsh double-pulse.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::A4, 80),
                BuzzerNote(Note::REST, 60),
                BuzzerNote(Note::A4, 80)
            };
            play(seq, 3);
            break;
        }

        case Emotion::SLEEPY:
        {
            // Long soft descending single note.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::F4, 350)
            };
            play(seq, 1);
            break;
        }

        case Emotion::THINKING:
        {
            // Three slow evenly-spaced ticks.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::E5,   60),
                BuzzerNote(Note::REST, 180),
                BuzzerNote(Note::E5,   60),
                BuzzerNote(Note::REST, 180),
                BuzzerNote(Note::E5,   60)
            };
            play(seq, 5);
            break;
        }

        case Emotion::SURPRISED:
        {
            // Sharp high single blip.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::C6, 50)
            };
            play(seq, 1);
            break;
        }

        case Emotion::LOVE:
        {
            // Gentle two-note ascending, soft.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::E5, 120),
                BuzzerNote(Note::G5, 150)
            };
            play(seq, 2);
            break;
        }

        default:
            break;
    }
}

// --------------------------------------------------
// Trigger: touch gesture
// --------------------------------------------------

void BuzzerManager::playGestureSound(GestureType gesture)
{
    switch (gesture)
    {
        case GestureType::NONE:
            return;

        case GestureType::SINGLE_TAP:
        {
            const BuzzerNote seq[] = {
                BuzzerNote(Note::C6, 30)
            };
            play(seq, 1);
            break;
        }

        case GestureType::DOUBLE_TAP:
        {
            const BuzzerNote seq[] = {
                BuzzerNote(Note::C6,  30),
                BuzzerNote(Note::REST, 20),
                BuzzerNote(Note::E6,  30)
            };
            play(seq, 3);
            break;
        }

        case GestureType::TRIPLE_TAP:
        {
            const BuzzerNote seq[] = {
                BuzzerNote(Note::C6,  25),
                BuzzerNote(Note::REST, 15),
                BuzzerNote(Note::E6,  25),
                BuzzerNote(Note::REST, 15),
                BuzzerNote(Note::G6,  25)
            };
            play(seq, 5);
            break;
        }

        case GestureType::QUAD_TAP:
        {
            // Mode switch -- neutral single tick.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::E5, 50)
            };
            play(seq, 1);
            break;
        }

        case GestureType::PENTA_TAP:
        {
            // Mode switch -- same neutral tick.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::E5, 50)
            };
            play(seq, 1);
            break;
        }

        case GestureType::LONG_PRESS:
        {
            // Ascending sweep -- warm acknowledgment.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::C5, 80),
                BuzzerNote(Note::E5, 80),
                BuzzerNote(Note::G5, 100)
            };
            play(seq, 3);
            break;
        }

        case GestureType::VERY_LONG_PRESS:
        {
            // Longer ascending sweep -- deep acknowledgment.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::C4,  70),
                BuzzerNote(Note::E4,  70),
                BuzzerNote(Note::G4,  70),
                BuzzerNote(Note::C5, 100)
            };
            play(seq, 4);
            break;
        }

        default:
            break;
    }
}

// --------------------------------------------------
// Trigger: notification
// --------------------------------------------------

void BuzzerManager::playNotificationSound(NotificationType type)
{
    switch (type)
    {
        case NotificationType::CALL:
        {
            // Two-tone ring, looping until stopNotification().
            const BuzzerNote seq[] = {
                BuzzerNote(Note::A5,  200),
                BuzzerNote(Note::E5,  200),
                BuzzerNote(Note::REST, 300)
            };
            play(seq, 3, true);
            break;
        }

        case NotificationType::MESSAGE:
        {
            // Single soft ping.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::E5, 100)
            };
            play(seq, 1);
            break;
        }

        case NotificationType::NOTIFICATION:
        {
            // Two quick ascending blips.
            const BuzzerNote seq[] = {
                BuzzerNote(Note::C5,  80),
                BuzzerNote(Note::REST, 40),
                BuzzerNote(Note::E5,  80)
            };
            play(seq, 3);
            break;
        }

        case NotificationType::NONE:
        default:
            stopNotification();
            break;
    }
}

void BuzzerManager::stopNotification()
{
    m_playing = false;
    m_looping = false;
    silence();
}

// --------------------------------------------------
// Per-loop update
// --------------------------------------------------

void BuzzerManager::update()
{
    if (!m_playing)
    {
        return;
    }

    unsigned long now = millis();

    if (now - m_noteStartTime >=
        m_notes[m_currentNote].durationMs)
    {
        m_currentNote++;

        if (m_currentNote >= m_noteCount)
        {
            if (m_looping)
            {
                m_currentNote = 0;
            }
            else
            {
                m_playing = false;
                silence();
                return;
            }
        }

        startNote(m_notes[m_currentNote]);
    }
}

// --------------------------------------------------
// Internal helpers
// --------------------------------------------------

void BuzzerManager::play(
    const BuzzerNote* notes,
    uint8_t count,
    bool loop)
{
    if (count == 0 || count > MAX_NOTES)
    {
        return;
    }

    for (uint8_t i = 0; i < count; i++)
    {
        m_notes[i] = notes[i];
    }

    m_noteCount   = count;
    m_currentNote = 0;
    m_looping     = loop;
    m_playing     = true;

    startNote(m_notes[0]);
}

void BuzzerManager::startNote(const BuzzerNote& note)
{
    m_noteStartTime = millis();

    if (note.frequency == 0)
    {
        buzzerSilence(BuzzerPin::PIN);
    }
    else
    {
        buzzerTone(BuzzerPin::PIN, note.frequency);
    }
}

void BuzzerManager::silence()
{
    buzzerSilence(BuzzerPin::PIN);
}