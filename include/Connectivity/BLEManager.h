#pragma once

#include <Arduino.h>
#include <NimBLEDevice.h>

#include "Core/DeskBuddyState.h"
#include "Notification/PhoneNotification.h"
#include "Connectivity/BLECommand.h"

class BLEManager
{
public:
    BLEManager();

    bool begin(
        const String &deviceName);

    void update();

    void updateState(
        const DeskBuddyState &state);

    bool hasPendingNotification() const;

    NotificationType getPendingNotification();

    bool hasPendingCommand() const;

    BLECommand getPendingCommand();

private:
    NimBLEServer *m_server;
    NimBLEService *m_service;

    NimBLECharacteristic *m_deviceNameCharacteristic;
    NimBLECharacteristic *m_emotionCharacteristic;
    NimBLECharacteristic *m_happinessCharacteristic;
    NimBLECharacteristic *m_energyCharacteristic;
    NimBLECharacteristic *m_sleepinessCharacteristic;
    NimBLECharacteristic *m_frustrationCharacteristic;

    // Phone -> DeskBuddy
    NimBLECharacteristic *m_notificationInputCharacteristic;

    NotificationType m_pendingNotification;

    BLECommand m_pendingCommand;

    String m_lastEmotion;

    

    int m_lastHappiness;
    int m_lastEnergy;
    int m_lastSleepiness;
    int m_lastFrustration;
};

class DeskBuddyServerCallbacks
    : public NimBLEServerCallbacks
{
public:

    void onDisconnect(
        NimBLEServer* server,
        NimBLEConnInfo& connInfo,
        int reason) override;
};