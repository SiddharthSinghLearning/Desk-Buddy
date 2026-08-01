#include "Display/BootRenderer.h"

#include <Arduino.h>

BootRenderer::BootRenderer(DisplayManager &displayManager)
    : m_displayManager(displayManager)
{
}

void BootRenderer::draw(AnimationEngine &animation)
{
    auto &d = m_displayManager.getDisplay();

    d.clearBuffer();

    constexpr int CENTER_X = 64;
    constexpr int CENTER_Y = 30;

    constexpr int LINE_HALF = 18;
    constexpr int EYE_RADIUS = 8;

    constexpr int LEFT_X = CENTER_X - LINE_HALF;
    constexpr int RIGHT_X = CENTER_X + LINE_HALF;

    //-------------------------------------------------
    // Splash screen
    //-------------------------------------------------

    if (animation.getBootPhase() == BootPhase::INIT)
    {
        d.setFont(u8g2_font_7x14B_tf);

        const char *title = "Desk Buddy";

        int width = d.getStrWidth(title);

        int x = (128 - width) / 2;
        int y = 26;

        d.drawStr(x, y, title);

        // Decorative divider
        // Progress bar: fills over the 6s INIT window
        // Outer border
        d.drawRFrame(20, 32, 88, 8, 2);

        // Fill — clamp to bar interior width (84px max)
        float progress = (float)millis() / 8000.0f;
        if (progress > 1.0f)
            progress = 1.0f;

        int fillWidth = (int)(84.0f * progress);

        if (fillWidth > 0)
        {
            d.drawBox(22, 34, fillWidth, 4);
        }

        d.setFont(u8g2_font_5x8_tf);

        const char *subtitle = "Initializing";

        width = d.getStrWidth(subtitle);

        d.drawStr((128 - width) / 2, 50, subtitle);

        d.sendBuffer();
        return;
    }

    d.sendBuffer();
}