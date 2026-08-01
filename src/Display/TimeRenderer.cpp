#include "Display/TimeRenderer.h"

#include <U8g2lib.h>

// --------------------------------------------------
// Constructor
// --------------------------------------------------

TimeRenderer::TimeRenderer(
    DisplayManager& displayManager)
    : m_displayManager(
          displayManager)
{
}

// --------------------------------------------------
// Draw
// --------------------------------------------------

void TimeRenderer::draw(
    const String& time,
    const String& date)
{
    auto& display =
        m_displayManager.getDisplay();

    display.clearBuffer();

    // ----------------------------------
    // Split Time + AM/PM
    // ----------------------------------

    String timePart = time;
    String amPm = "";

    int spaceIndex =
        time.indexOf(' ');

    if (spaceIndex > 0)
    {
        timePart =
            time.substring(
                0,
                spaceIndex);

        amPm =
            time.substring(
                spaceIndex + 1);
    }

    // ----------------------------------
    // Main Time
    // ----------------------------------

    display.setFont(
        u8g2_font_logisoso24_tf);

    int timeWidth =
        display.getStrWidth(
            timePart.c_str());

    // ----------------------------------
    // Small AM/PM
    // ----------------------------------

    display.setFont(
        u8g2_font_5x8_tf);

    int amPmWidth = 0;

    if (!amPm.isEmpty())
    {
        amPmWidth =
            display.getStrWidth(
                amPm.c_str());
    }

    // ----------------------------------
    // Combined Centering
    // ----------------------------------

    const int gap = 2;

    int totalWidth =
        timeWidth +
        (amPm.isEmpty()
             ? 0
             : gap + amPmWidth);

    int startX =
        (128 - totalWidth) / 2;

    // ----------------------------------
    // Draw Time
    // ----------------------------------

    display.setFont(
        u8g2_font_logisoso24_tf);

    display.drawStr(
        startX,
        36,
        timePart.c_str());

    // ----------------------------------
    // Draw Small AM/PM
    // ----------------------------------

    if (!amPm.isEmpty())
    {
        display.setFont(
            u8g2_font_5x8_tf);

        display.drawStr(
            startX +
                timeWidth +
                gap,
            36,
            amPm.c_str());
    }

    // ----------------------------------
    // Draw Date
    // ----------------------------------

    display.setFont(
        u8g2_font_6x12_tf);

    int dateWidth =
        display.getStrWidth(
            date.c_str());

    display.drawStr(
        (128 - dateWidth) / 2,
        56,
        date.c_str());

    display.sendBuffer();
}