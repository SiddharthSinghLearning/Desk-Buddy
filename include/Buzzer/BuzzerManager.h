#pragma once

#include <Arduino.h>

#include "Emotion/EmotionManager.h"
#include "Notification/PhoneNotification.h"
#include "Input/TouchManager.h"

// --------------------------------------------------
// BuzzerManager
// --------------------------------------------------
//
// Drives the passive buzzer on GPIO 17 via LEDC PWM.
// All sound is non-blocking: a sequence of notes is
// loaded into a fixed-size slot array, and update()
// steps through them using millis(). No delay() anywhere.
//
// Three trigger types:
//   playEmotionSound()     -- called when emotion changes
//   playGestureSound()     -- called on every touch gesture
//   playNotificationSound()-- called when a notification arrives
//   stopNotification()     -- called when notification is cleared
//                             (stops looping call ring)

namespace BuzzerPin
{
    constexpr uint8_t PIN = 17;
}

struct BuzzerNote
{
    uint16_t frequency; // Hz, 0 = silence/rest
    uint16_t durationMs;

    BuzzerNote()
        : frequency(0),
          durationMs(0)
    {
    }

    BuzzerNote(uint16_t freq, uint16_t dur)
        : frequency(freq),
          durationMs(dur)
    {
    }
};

class BuzzerManager
{
public:
    BuzzerManager();

    void begin();

    // Trigger calls -- each loads a note sequence and
    // starts playing from the first note immediately.
    void playEmotionSound(Emotion emotion);
    void playGestureSound(GestureType gesture);
    void playNotificationSound(NotificationType type);

    // Stops a looping notification sound (e.g. call ended).
    void stopNotification();

    // Call every loop iteration.
    void update();

private:
    // Maximum notes in a single sound sequence. Longest
    // sequence (boot / very long press) is 4 notes; 8
    // gives comfortable headroom without heap allocation.
    static constexpr uint8_t MAX_NOTES = 8;

    BuzzerNote m_notes[MAX_NOTES];
    uint8_t m_noteCount;
    uint8_t m_currentNote;

    bool m_playing;
    bool m_looping;         // true for call ring only

    unsigned long m_noteStartTime;

    // Loads a sequence and starts playing immediately.
    // If loop is true the sequence repeats until stopNotification().
    void play(
        const BuzzerNote* notes,
        uint8_t count,
        bool loop = false);

    void startNote(const BuzzerNote& note);
    void silence();

    static constexpr uint8_t  PWM_CHANNEL_BUZZER = 8; // channels 0-7 used by LEDs
    static constexpr uint8_t  PWM_RESOLUTION      = 8;
};