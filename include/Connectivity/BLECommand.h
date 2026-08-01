#pragma once

#include <Arduino.h>

enum class BLECommandType
{
    NONE,
    NOTIFICATION,
    WIFI_CONFIG
};

struct BLECommand
{
    BLECommandType type =
        BLECommandType::NONE;

    String ssid = "";
    String password = "";
};