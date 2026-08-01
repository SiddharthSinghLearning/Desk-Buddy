#include "Notification/NotificationManager.h"

NotificationManager::NotificationManager()
    :
    m_hasActiveNotification(false)
{
}

void NotificationManager::update()
{
    if (!m_hasActiveNotification)
    {
        return;
    }

    if (millis() - m_notification.timestamp >=
        getDuration())
    {
        clearNotification();
    }
}

void NotificationManager::showNotification(
    NotificationType type)
{
    uint8_t newPriority =
        getPriority(type);

    if (m_hasActiveNotification)
    {
        uint8_t currentPriority =
            m_notification.priority;

        if (newPriority < currentPriority)
        {
            return;
        }
    }

    m_notification.type = type;

    m_notification.timestamp =
        millis();

    m_notification.priority =
        newPriority;

    m_hasActiveNotification = true;
}

void NotificationManager::clearNotification()
{
    m_notification.type =
        NotificationType::NONE;

    m_notification.timestamp = 0;

    m_notification.priority = 0;

    m_hasActiveNotification = false;
}

bool NotificationManager::hasActiveNotification() const
{
    return m_hasActiveNotification;
}

NotificationType
NotificationManager::getNotificationType() const
{
    return m_notification.type;
}

unsigned long
NotificationManager::getDuration() const
{
    switch (m_notification.type)
    {
    case NotificationType::CALL:
        return 10000;

    case NotificationType::MESSAGE:
        return 5000;

    case NotificationType::NOTIFICATION:
        return 3000;

    default:
        return 0;
    }
}

uint8_t
NotificationManager::getPriority(
    NotificationType type) const
{
    switch (type)
    {
    case NotificationType::CALL:
        return 3;

    case NotificationType::MESSAGE:
        return 2;

    case NotificationType::NOTIFICATION:
        return 1;

    default:
        return 0;
    }
}