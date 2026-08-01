#pragma once

#include <Arduino.h>

class PreferencesManager;

class IdentityManager
{
public:

    IdentityManager(PreferencesManager& preferencesManager);

    bool begin();

    String getDeviceName() const;

    String getUniqueID() const;

    void setDeviceName(const String& name);

private:

    PreferencesManager& preferencesManager;

    String deviceName;
    String uniqueID;

    String generateUniqueID();
};