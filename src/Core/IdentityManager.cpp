#include "Core/IdentityManager.h"
#include "Core/PreferencesManager.h"

#include <WiFi.h>

IdentityManager::IdentityManager(
    PreferencesManager& preferencesManager)
    :
    preferencesManager(preferencesManager)
{
}

bool IdentityManager::begin()
{
    uniqueID = generateUniqueID();

    deviceName = preferencesManager.loadDeviceName();

    if (deviceName.isEmpty())
    {
        deviceName = "MonsterBuddy_" + uniqueID;

        preferencesManager.saveDeviceName(deviceName);
    }

    return true;
}

String IdentityManager::getDeviceName() const
{
    return deviceName;
}

String IdentityManager::getUniqueID() const
{
    return uniqueID;
}

void IdentityManager::setDeviceName(const String& name)
{
    deviceName = name;

    preferencesManager.saveDeviceName(name);
}

String IdentityManager::generateUniqueID()
{
    uint64_t chipID = ESP.getEfuseMac();

    char buffer[5];

    sprintf(
        buffer,
        "%04X",
        (uint16_t)(chipID & 0xFFFF));

    return String(buffer);
}