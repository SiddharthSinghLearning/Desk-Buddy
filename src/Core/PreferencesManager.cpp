#include "Core/PreferencesManager.h"

bool PreferencesManager::begin()
{
    return preferences.begin("deskbuddy", false);
}

bool PreferencesManager::saveDeviceName(const String& name)
{
    size_t written = preferences.putString("device_name", name);
    return written > 0;
}

String PreferencesManager::loadDeviceName()
{
    return preferences.getString("device_name", "");
}

bool PreferencesManager::clearAll()
{
    preferences.clear();
    return true;
}