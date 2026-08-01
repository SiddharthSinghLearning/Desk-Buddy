#include "Display/NotificationRenderer.h"

#include <U8g2lib.h>

NotificationRenderer::NotificationRenderer(
    DisplayManager& displayManager)
    :
    m_displayManager(displayManager)
{
}

void NotificationRenderer::draw(
    NotificationType type)
{
    switch (type)
    {
    case NotificationType::CALL:
        drawCallIcon();
        break;

    case NotificationType::MESSAGE:
        drawMessageIcon();
        break;

    case NotificationType::NOTIFICATION:
        drawBellIcon();
        break;

    default:
        break;
    }
}

// --------------------------------------------------
// CALL
// --------------------------------------------------

void NotificationRenderer::drawCallIcon()
{
    U8G2& display =
        m_displayManager.getDisplay();

    int shake =
        ((millis() / 150) % 2 == 0)
            ? -2
            : 2;

    int x = 64 + shake;
    int y = 32;

    display.clearBuffer();

    display.drawCircle(x, y, 12);

    display.drawLine(
        x - 6,
        y - 6,
        x + 6,
        y + 6);

    display.drawLine(
        x - 6,
        y + 6,
        x + 6,
        y - 6);

    display.sendBuffer();
}

// --------------------------------------------------
// MESSAGE
// --------------------------------------------------

void NotificationRenderer::drawMessageIcon()
{
    U8G2& display =
        m_displayManager.getDisplay();

    int bob =
        ((millis() / 250) % 2 == 0)
            ? -2
            : 2;

    int x = 44;
    int y = 20 + bob;

    display.clearBuffer();

    display.drawFrame(
        x,
        y,
        40,
        24);

    display.drawLine(
        x,
        y,
        x + 20,
        y + 12);

    display.drawLine(
        x + 40,
        y,
        x + 20,
        y + 12);

    display.sendBuffer();
}

// --------------------------------------------------
// BELL
// --------------------------------------------------

void NotificationRenderer::drawBellIcon()
{
    U8G2& display =
        m_displayManager.getDisplay();

    int swing =
        ((millis() / 180) % 2 == 0)
            ? -2
            : 2;

    int x = 64 + swing;
    int y = 22;

    display.clearBuffer();

    display.drawCircle(
        x,
        y,
        10);

    display.drawBox(
        x - 8,
        y,
        16,
        12);

    display.drawDisc(
        x,
        y + 14,
        2);

    display.sendBuffer();
}