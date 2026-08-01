#include "Display/FaceRenderer.h"

FaceRenderer::FaceRenderer(DisplayManager &displayManager)
    : m_displayManager(displayManager)
{
}

void FaceRenderer::drawFace(
    Emotion emotion,
    float eyeOpenness,
    int offsetX,
    int offsetY)
{
    switch (emotion)
    {
    case Emotion::IDLE:
        drawIdle(eyeOpenness, offsetX, offsetY);
        break;

    case Emotion::HAPPY:
        drawHappy(eyeOpenness, offsetX, offsetY);
        break;

    case Emotion::EXCITED:
        drawExcited(eyeOpenness, offsetX, offsetY);
        break;

    case Emotion::SAD:
        drawSad(eyeOpenness, offsetX, offsetY);
        break;

    case Emotion::ANGRY:
        drawAngry(eyeOpenness, offsetX, offsetY);
        break;

    case Emotion::SLEEPY:
        drawSleepy(eyeOpenness, offsetX, offsetY);
        break;

    case Emotion::THINKING:
        drawThinking(eyeOpenness, offsetX, offsetY);
        break;

    case Emotion::SURPRISED:
        drawSurprised(eyeOpenness, offsetX, offsetY);
        break;

    case Emotion::LOVE:
        drawLove(eyeOpenness, offsetX, offsetY);
        break;
    }
}

// ============================
// IDLE
// ============================

void FaceRenderer::drawIdle(
    float eyeOpenness,
    int offsetX,
    int offsetY)
{
    auto &d = m_displayManager.getDisplay();

    d.clearBuffer();

    const int eyeRadius = 8;

    const int leftEyeX = 40 + offsetX;
    const int rightEyeX = 88 + offsetX;
    const int eyeY = 30 + offsetY;

    if (eyeOpenness > 0.8f)
    {
        d.drawDisc(leftEyeX, eyeY, eyeRadius);
        d.drawCircle(leftEyeX, eyeY, eyeRadius);

        d.drawDisc(rightEyeX, eyeY, eyeRadius);
        d.drawCircle(rightEyeX, eyeY, eyeRadius);
    }
    else if (eyeOpenness > 0.15f)
    {
        int eyeHeight =
            max(2, (int)(eyeRadius * 2 * eyeOpenness));

        d.drawBox(
            leftEyeX - eyeRadius,
            eyeY - eyeHeight / 2,
            eyeRadius * 2,
            eyeHeight);

        d.drawBox(
            rightEyeX - eyeRadius,
            eyeY - eyeHeight / 2,
            eyeRadius * 2,
            eyeHeight);
    }
    else
    {
        d.drawLine(
            leftEyeX - eyeRadius,
            eyeY,
            leftEyeX + eyeRadius,
            eyeY);

        d.drawLine(
            rightEyeX - eyeRadius,
            eyeY,
            rightEyeX + eyeRadius,
            eyeY);
    }

    d.drawLine(46 + offsetX, 29 + offsetY, 82 + offsetX, 29 + offsetY);
    d.drawLine(46 + offsetX, 30 + offsetY, 82 + offsetX, 30 + offsetY);
    d.drawLine(46 + offsetX, 31 + offsetY, 82 + offsetX, 31 + offsetY);

    d.sendBuffer();
}

// ============================
// ANGRY
// ============================

void FaceRenderer::drawAngry(
    float eyeOpenness,
    int offsetX,
    int offsetY)
{
    auto &d = m_displayManager.getDisplay();

    d.clearBuffer();

    d.drawLine(28 + offsetX, 20 + offsetY, 44 + offsetX, 28 + offsetY);
    d.drawLine(28 + offsetX, 21 + offsetY, 44 + offsetX, 29 + offsetY);
    d.drawLine(28 + offsetX, 22 + offsetY, 44 + offsetX, 30 + offsetY);
    d.drawLine(28 + offsetX, 23 + offsetY, 44 + offsetX, 31 + offsetY);
    d.drawLine(28 + offsetX, 24 + offsetY, 44 + offsetX, 32 + offsetY);

    d.drawLine(28 + offsetX, 24 + offsetY, 44 + offsetX, 24 + offsetY);
    d.drawLine(30 + offsetX, 25 + offsetY, 44 + offsetX, 25 + offsetY);
    d.drawLine(32 + offsetX, 26 + offsetY, 44 + offsetX, 26 + offsetY);
    d.drawLine(34 + offsetX, 27 + offsetY, 44 + offsetX, 27 + offsetY);

    d.drawLine(84 + offsetX, 28 + offsetY, 100 + offsetX, 20 + offsetY);
    d.drawLine(84 + offsetX, 29 + offsetY, 100 + offsetX, 21 + offsetY);
    d.drawLine(84 + offsetX, 30 + offsetY, 100 + offsetX, 22 + offsetY);
    d.drawLine(84 + offsetX, 31 + offsetY, 100 + offsetX, 23 + offsetY);
    d.drawLine(84 + offsetX, 32 + offsetY, 100 + offsetX, 24 + offsetY);

    d.drawLine(84 + offsetX, 24 + offsetY, 100 + offsetX, 24 + offsetY);
    d.drawLine(84 + offsetX, 25 + offsetY, 98 + offsetX, 25 + offsetY);
    d.drawLine(84 + offsetX, 26 + offsetY, 96 + offsetX, 26 + offsetY);
    d.drawLine(84 + offsetX, 27 + offsetY, 94 + offsetX, 27 + offsetY);

    d.drawLine(46 + offsetX, 29 + offsetY, 82 + offsetX, 29 + offsetY);
    d.drawLine(46 + offsetX, 30 + offsetY, 82 + offsetX, 30 + offsetY);
    d.drawLine(46 + offsetX, 31 + offsetY, 82 + offsetX, 31 + offsetY);

    d.sendBuffer();
}

// ============================
// SLEEPY
// ============================

void FaceRenderer::drawSleepy(
    float eyeOpenness,
    int offsetX,
    int offsetY)
{
    auto &d = m_displayManager.getDisplay();

    d.clearBuffer();

    d.drawBox(30 + offsetX, 22 + offsetY, 16, 4);
    d.drawLine(30 + offsetX, 26 + offsetY, 44 + offsetX, 26 + offsetY);
    d.drawLine(32 + offsetX, 27 + offsetY, 44 + offsetX, 27 + offsetY);

    d.drawBox(82 + offsetX, 22 + offsetY, 16, 4);
    d.drawLine(82 + offsetX, 26 + offsetY, 96 + offsetX, 26 + offsetY);
    d.drawLine(84 + offsetX, 27 + offsetY, 96 + offsetX, 27 + offsetY);

    d.drawLine(46 + offsetX, 29 + offsetY, 82 + offsetX, 29 + offsetY);
    d.drawLine(46 + offsetX, 30 + offsetY, 82 + offsetX, 30 + offsetY);
    d.drawLine(46 + offsetX, 31 + offsetY, 82 + offsetX, 31 + offsetY);

    d.sendBuffer();
}

// ============================
// HAPPY
// ============================

void FaceRenderer::drawHappy(float, int offsetX, int offsetY)
{
    auto &d = m_displayManager.getDisplay();

    d.clearBuffer();

    d.drawLine(30 + offsetX, 32 + offsetY, 38 + offsetX, 26 + offsetY);
    d.drawLine(38 + offsetX, 26 + offsetY, 46 + offsetX, 32 + offsetY);

    d.drawLine(30 + offsetX, 33 + offsetY, 38 + offsetX, 27 + offsetY);
    d.drawLine(38 + offsetX, 27 + offsetY, 46 + offsetX, 33 + offsetY);

    d.drawLine(82 + offsetX, 32 + offsetY, 90 + offsetX, 26 + offsetY);
    d.drawLine(90 + offsetX, 26 + offsetY, 98 + offsetX, 32 + offsetY);

    d.drawLine(82 + offsetX, 33 + offsetY, 90 + offsetX, 27 + offsetY);
    d.drawLine(90 + offsetX, 27 + offsetY, 98 + offsetX, 33 + offsetY);

    d.drawLine(46 + offsetX, 29 + offsetY, 82 + offsetX, 29 + offsetY);
    d.drawLine(46 + offsetX, 30 + offsetY, 82 + offsetX, 30 + offsetY);
    d.drawLine(46 + offsetX, 31 + offsetY, 82 + offsetX, 31 + offsetY);

    d.sendBuffer();
}

// ============================
// EXCITED
// ============================

void FaceRenderer::drawExcited(float, int offsetX, int offsetY)
{
    auto &d = m_displayManager.getDisplay();

    d.clearBuffer();

    d.drawDisc(38 + offsetX, 30 + offsetY, 10);
    d.drawCircle(38 + offsetX, 30 + offsetY, 5);

    d.drawDisc(90 + offsetX, 30 + offsetY, 10);
    d.drawCircle(90 + offsetX, 30 + offsetY, 5);

    d.drawLine(46 + offsetX, 29 + offsetY, 82 + offsetX, 29 + offsetY);
    d.drawLine(46 + offsetX, 30 + offsetY, 82 + offsetX, 30 + offsetY);
    d.drawLine(46 + offsetX, 31 + offsetY, 82 + offsetX, 31 + offsetY);

    d.sendBuffer();
}

// ============================
// SAD
// ============================

void FaceRenderer::drawSad(float, int offsetX, int offsetY)
{
    auto &d = m_displayManager.getDisplay();

    d.clearBuffer();

    d.drawLine(30 + offsetX, 26 + offsetY, 38 + offsetX, 32 + offsetY);
    d.drawLine(38 + offsetX, 32 + offsetY, 46 + offsetX, 26 + offsetY);

    d.drawLine(30 + offsetX, 27 + offsetY, 38 + offsetX, 33 + offsetY);
    d.drawLine(38 + offsetX, 33 + offsetY, 46 + offsetX, 27 + offsetY);

    d.drawLine(82 + offsetX, 26 + offsetY, 90 + offsetX, 32 + offsetY);
    d.drawLine(90 + offsetX, 32 + offsetY, 98 + offsetX, 26 + offsetY);

    d.drawLine(82 + offsetX, 27 + offsetY, 90 + offsetX, 33 + offsetY);
    d.drawLine(90 + offsetX, 33 + offsetY, 98 + offsetX, 27 + offsetY);

    d.drawLine(46 + offsetX, 29 + offsetY, 82 + offsetX, 29 + offsetY);
    d.drawLine(46 + offsetX, 30 + offsetY, 82 + offsetX, 30 + offsetY);
    d.drawLine(46 + offsetX, 31 + offsetY, 82 + offsetX, 31 + offsetY);

    d.sendBuffer();
}

// ============================
// THINKING
// ============================

void FaceRenderer::drawThinking(float, int offsetX, int offsetY)
{
    auto &d = m_displayManager.getDisplay();

    d.clearBuffer();

    d.drawBox(32 + offsetX, 26 + offsetY, 14, 8);
    d.drawCircle(39 + offsetX, 30 + offsetY, 7);

    d.drawBox(84 + offsetX, 26 + offsetY, 14, 8);
    d.drawCircle(91 + offsetX, 30 + offsetY, 7);

    d.drawLine(46 + offsetX, 29 + offsetY, 82 + offsetX, 29 + offsetY);
    d.drawLine(46 + offsetX, 30 + offsetY, 82 + offsetX, 30 + offsetY);
    d.drawLine(46 + offsetX, 31 + offsetY, 82 + offsetX, 31 + offsetY);

    d.sendBuffer();
}

// ============================
// SURPRISED
// ============================

void FaceRenderer::drawSurprised(float, int offsetX, int offsetY)
{
    auto &d = m_displayManager.getDisplay();

    d.clearBuffer();

    d.drawCircle(38 + offsetX, 30 + offsetY, 10);
    d.drawCircle(38 + offsetX, 30 + offsetY, 9);

    d.drawCircle(90 + offsetX, 30 + offsetY, 10);
    d.drawCircle(90 + offsetX, 30 + offsetY, 9);

    d.drawLine(46 + offsetX, 29 + offsetY, 82 + offsetX, 29 + offsetY);
    d.drawLine(46 + offsetX, 30 + offsetY, 82 + offsetX, 30 + offsetY);
    d.drawLine(46 + offsetX, 31 + offsetY, 82 + offsetX, 31 + offsetY);

    d.sendBuffer();
}

// ============================
// LOVE
// ============================

void FaceRenderer::drawLove(float, int offsetX, int offsetY)
{
    auto &d = m_displayManager.getDisplay();

    d.clearBuffer();

    d.drawDisc(35 + offsetX, 28 + offsetY, 4);
    d.drawDisc(41 + offsetX, 28 + offsetY, 4);
    d.drawTriangle(31 + offsetX, 30 + offsetY, 45 + offsetX, 30 + offsetY, 38 + offsetX, 40 + offsetY);

    d.drawDisc(87 + offsetX, 28 + offsetY, 4);
    d.drawDisc(93 + offsetX, 28 + offsetY, 4);
    d.drawTriangle(83 + offsetX, 30 + offsetY, 97 + offsetX, 30 + offsetY, 90 + offsetX, 40 + offsetY);

    d.drawLine(46 + offsetX, 29 + offsetY, 82 + offsetX, 29 + offsetY);
    d.drawLine(46 + offsetX, 30 + offsetY, 82 + offsetX, 30 + offsetY);
    d.drawLine(46 + offsetX, 31 + offsetY, 82 + offsetX, 31 + offsetY);

    d.sendBuffer();
}