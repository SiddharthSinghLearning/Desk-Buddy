#pragma once

#include <Arduino.h>
#include <Preferences.h>

class PreferencesManager
{
public:

    bool begin();

    bool saveDeviceName(const String& name);

    String loadDeviceName();

    bool clearAll();

private:

    Preferences preferences;
};