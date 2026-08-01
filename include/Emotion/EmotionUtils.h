#pragma once

#include "Emotion/EmotionManager.h"

inline const char* emotionToString(Emotion emotion)
{
    switch (emotion)
    {
        case Emotion::IDLE:       return "IDLE";
        case Emotion::HAPPY:      return "HAPPY";
        case Emotion::EXCITED:    return "EXCITED";
        case Emotion::SAD:        return "SAD";
        case Emotion::ANGRY:      return "ANGRY";
        case Emotion::SLEEPY:     return "SLEEPY";
        case Emotion::THINKING:   return "THINKING";
        case Emotion::SURPRISED:  return "SURPRISED";
        case Emotion::LOVE:       return "LOVE";

        default:
            return "UNKNOWN";
    }
}