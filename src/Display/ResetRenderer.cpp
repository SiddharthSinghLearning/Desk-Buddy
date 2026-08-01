#include "Display/ResetRenderer.h"

ResetRenderer::ResetRenderer(ResetManager& resetManager)
    : m_resetManager(resetManager)
{
}

void ResetRenderer::render(U8G2& display)
{
    display.clearBuffer();

    uint8_t seconds  = m_resetManager.getSecondsRemaining();
    float   progress = m_resetManager.getCountdownProgress();

    // --------------------------------------------------
    // Title
    // --------------------------------------------------

    display.setFont(u8g2_font_7x14B_tf);

    const char* title = "FACTORY RESET";
    int titleWidth    = display.getStrWidth(title);

    display.drawStr((128 - titleWidth) / 2, 14, title);

    // --------------------------------------------------
    // Subtitle
    // --------------------------------------------------

    display.setFont(u8g2_font_5x8_tf);

    const char* sub  = "Press again to confirm";
    int subWidth     = display.getStrWidth(sub);

    display.drawStr((128 - subWidth) / 2, 26, sub);

    // --------------------------------------------------
    // Countdown number (large, centered)
    // --------------------------------------------------

    // u8g2_font_logisoso24_tf gives large digits without
    // needing custom fonts -- 24px tall numerals.
    display.setFont(u8g2_font_logisoso20_tf);

    char buf[4];
    snprintf(buf, sizeof(buf), "%d", (int)seconds);

    int numWidth = display.getStrWidth(buf);

    // Center vertically in the remaining space (y26..y54).
    display.drawStr((128 - numWidth) / 2, 52, buf);

    // --------------------------------------------------
    // Progress bar (empties as time runs out)
    // --------------------------------------------------
    // Bar fills LEFT as time expires so visually it
    // "drains" from right to left -- feels like a
    // countdown rather than a loading bar.

    const int barX      = 14;
    const int barY      = 56;
    const int barWidth  = 100;
    const int barHeight = 6;
    const int barRadius = 2;

    // Outer border
    display.drawRFrame(barX, barY, barWidth, barHeight, barRadius);

    // Inner fill: starts full (progress=0) drains to empty (progress=1)
    float remaining = 1.0f - progress;
    int fillWidth   = (int)((barWidth - 4) * remaining);

    if (fillWidth > 0)
    {
        display.drawBox(barX + 2, barY + 2, fillWidth, barHeight - 4);
    }

    display.sendBuffer();
}