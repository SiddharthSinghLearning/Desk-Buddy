#include "Display/WeatherRenderer.h"

#include <U8g2lib.h>

// --------------------------------------------------
// Constructor
// --------------------------------------------------

WeatherRenderer::WeatherRenderer(
    DisplayManager &displayManager)
    : m_displayManager(
          displayManager)
{
}

// --------------------------------------------------
// Draw
// --------------------------------------------------

void WeatherRenderer::draw(
    const WeatherData &weather)
{
    auto &display =
        m_displayManager.getDisplay();

    display.clearBuffer();

    if (!weather.valid)
    {
        display.setFont(
            u8g2_font_6x12_tf);

        display.drawStr(
            13,
            34,
            "Weather Unavailable");

        display.sendBuffer();
        return;
    }

    unsigned long frame =
        (millis() / 500) % 2;

    // ----------------------------------
    // Weather Icon
    // Smaller Weather Icon
    //----------------------------------

    const int cx = 64;
    const int cy = 16;

    if (weather.condition == "Clear")
    {
        // Sun
        display.drawCircle(cx, cy, 6);

        if (frame == 0)
        {
            display.drawLine(cx, cy - 10, cx, cy - 8);
            display.drawLine(cx, cy + 8, cx, cy + 10);
            display.drawLine(cx - 10, cy, cx - 8, cy);
            display.drawLine(cx + 8, cy, cx + 10, cy);
        }
        else
        {
            display.drawLine(cx - 7, cy - 7, cx - 9, cy - 9);
            display.drawLine(cx + 7, cy + 7, cx + 9, cy + 9);
            display.drawLine(cx - 7, cy + 7, cx - 9, cy + 9);
            display.drawLine(cx + 7, cy - 7, cx + 9, cy - 9);
        }
    }
    else if (weather.condition == "Clouds")
    {
        int dx = frame ? 1 : 0;

        display.drawDisc(cx - 6 + dx, cy + 2, 5);
        display.drawDisc(cx + 2 + dx, cy, 7);
        display.drawDisc(cx + 10 + dx, cy + 2, 5);

        display.drawBox(cx - 12 + dx, cy + 2, 24, 7);
    }
    else if (weather.condition == "Rain")
    {
        display.drawDisc(cx - 6, cy + 2, 5);
        display.drawDisc(cx + 2, cy, 7);
        display.drawDisc(cx + 10, cy + 2, 5);

        display.drawBox(cx - 12, cy + 2, 24, 7);

        int y = frame ? 28 : 25;

        display.drawLine(cx - 6, y, cx - 6, y + 3);
        display.drawLine(cx + 2, y + 1, cx + 2, y + 4);
        display.drawLine(cx + 10, y, cx + 10, y + 3);
    }
    else
    {
        display.drawDisc(cx, cy + 1, 7);
    }

    // ----------------------------------
    // Temperature
    // ----------------------------------

    char tempBuffer[16];

    snprintf(
        tempBuffer,
        sizeof(tempBuffer),
        "%d%cC",
        weather.temperature,
        176);

    display.setFont(
        u8g2_font_logisoso18_tf);

    int width =
        display.getStrWidth(
            tempBuffer);

    display.drawStr(
        (128 - width) / 2,
        50,
        tempBuffer);

    // ----------------------------------
    // Bottom Info
    // ----------------------------------

    String bottomText =
        weather.condition +
        " | " +
        String(weather.humidity) +
        "% Humidity";

    display.setFont(
        u8g2_font_5x8_tf);

    width =
        display.getStrWidth(
            bottomText.c_str());

    display.drawStr(
        (128 - width) / 2,
        63,
        bottomText.c_str());

    display.sendBuffer();
}