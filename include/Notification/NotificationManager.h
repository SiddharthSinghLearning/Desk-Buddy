#pragma once

#include <Arduino.h>

#include "Notification/NotificationEvent.h"

class NotificationManager
{
public:

    NotificationManager();

    void update();

    void showNotification(
        NotificationType type);

    void clearNotification();

    bool hasActiveNotification() const;

    NotificationType getNotificationType() const;

private:

    NotificationEvent m_notification;

    bool m_hasActiveNotification;

    unsigned long getDuration() const;

    uint8_t getPriority(
        NotificationType type) const;
};