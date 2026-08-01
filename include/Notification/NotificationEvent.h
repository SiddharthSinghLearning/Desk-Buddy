#pragma once

#include <Arduino.h>
#include "Notification/PhoneNotification.h"

struct NotificationEvent
{
    NotificationType type =
        NotificationType::NONE;

    unsigned long timestamp = 0;

    uint8_t priority = 0;
};