#pragma once

#include "Display/DisplayManager.h"
#include "Emotion/EmotionManager.h"

class FaceRenderer
{
public:
    explicit FaceRenderer(DisplayManager &displayManager);

    void drawFace(
        Emotion emotion,
        float eyeOpenness,
        int offsetX,
        int offsetY);

private:
    DisplayManager &m_displayManager;

    void drawIdle(
        float eyeOpenness,
        int offsetX,
        int offsetY);

    void drawAngry(
        float eyeOpenness,
        int offsetX,
        int offsetY);

    void drawSleepy(
        float eyeOpenness,
        int offsetX,
        int offsetY);

    void drawHappy(
        float eyeOpenness,
        int offsetX,
        int offsetY);

    void drawExcited(
        float eyeOpenness,
        int offsetX,
        int offsetY);

    void drawSad(
        float eyeOpenness,
        int offsetX,
        int offsetY);

    void drawThinking(
        float eyeOpenness,
        int offsetX,
        int offsetY);

    void drawSurprised(
        float eyeOpenness,
        int offsetX,
        int offsetY);

    void drawLove(
        float eyeOpenness,
        int offsetX,
        int offsetY);
};