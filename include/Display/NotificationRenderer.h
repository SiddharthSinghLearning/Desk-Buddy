#pragma once

#include <Arduino.h>

#include "Display/DisplayManager.h"
#include "Notification/PhoneNotification.h"

class NotificationRenderer
{
public:

    NotificationRenderer(
        DisplayManager& displayManager);

    void draw(
        NotificationType type);

private:

    DisplayManager& m_displayManager;

    void drawCallIcon();
    void drawMessageIcon();
    void drawBellIcon();
};