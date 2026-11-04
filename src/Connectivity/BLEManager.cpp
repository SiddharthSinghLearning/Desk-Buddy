#include "Connectivity/BLEManager.h"

#include "Emotion/EmotionUtils.h"

//--------------------------------------------------
// Server Callbacks
//--------------------------------------------------
void DeskBuddyServerCallbacks::onDisconnect(
    NimBLEServer *server,
    NimBLEConnInfo &connInfo,
    int reason)
{
    Serial.println(
        "BLE Client Disconnected");

    NimBLEDevice::startAdvertising();

    Serial.println(
        "Advertising Restarted");
}

// --------------------------------------------------
// Notification Callback
// --------------------------------------------------

class NotificationInputCallback
    : public NimBLECharacteristicCallbacks
{
public:
    NotificationInputCallback(
        NotificationType *pendingNotification,
        BLECommand *pendingCommand)
        : m_pendingNotification(
              pendingNotification),
          m_pendingCommand(
              pendingCommand)
    {
    }

    void onWrite(
        NimBLECharacteristic *characteristic,
        NimBLEConnInfo &connInfo)
        override
    {
        std::string raw =
            characteristic->getValue();

        String value =
            String(raw.c_str());

        value.trim();

        Serial.print("BLE RX: [");
        Serial.print(value);
        Serial.println("]");

        // ----------------------------------
        // Notifications
        // ----------------------------------

        if (value == "CALL")
        {
            *m_pendingNotification =
                NotificationType::CALL;

            Serial.println(
                "Incoming CALL");

            return;
        }

        if (value == "MESSAGE")
        {
            *m_pendingNotification =
                NotificationType::MESSAGE;

            Serial.println(
                "Incoming MESSAGE");

            return;
        }

        if (value == "NOTIFICATION")
        {
            *m_pendingNotification =
                NotificationType::NOTIFICATION;

            Serial.println(
                "Incoming NOTIFICATION");

            return;
        }

        // ----------------------------------
        // WiFi Config
        // WIFI:ssid:password
        // ----------------------------------

        if (value.startsWith("WIFI:"))
        {
            int firstColon =
                value.indexOf(':');

            int secondColon =
                value.indexOf(
                    ':',
                    firstColon + 1);

            if (secondColon < 0)
            {
                Serial.println(
                    "Invalid WIFI command");

                return;
            }

            m_pendingCommand->type =
                BLECommandType::WIFI_CONFIG;

            m_pendingCommand->ssid =
                value.substring(
                    firstColon + 1,
                    secondColon);

            m_pendingCommand->password =
                value.substring(
                    secondColon + 1);

            Serial.println(
                "WiFi Config Received");

            Serial.print("SSID: ");
            Serial.println(
                m_pendingCommand->ssid);

            return;
        }

        Serial.println(
            "Unknown BLE Command");
    }

private:
    NotificationType *
        m_pendingNotification;

    BLECommand *
        m_pendingCommand;
};

// --------------------------------------------------
// Constructor
// --------------------------------------------------

BLEManager::BLEManager()
    : m_server(nullptr),
      m_service(nullptr),

      m_deviceNameCharacteristic(nullptr),
      m_emotionCharacteristic(nullptr),
      m_happinessCharacteristic(nullptr),
      m_energyCharacteristic(nullptr),
      m_sleepinessCharacteristic(nullptr),
      m_frustrationCharacteristic(nullptr),

      m_notificationInputCharacteristic(nullptr),

      m_pendingNotification(
          NotificationType::NONE),

      m_pendingCommand(),

      m_lastEmotion(""),

      m_lastHappiness(-1),
      m_lastEnergy(-1),
      m_lastSleepiness(-1),
      m_lastFrustration(-1)
{
}

// --------------------------------------------------
// Begin
// --------------------------------------------------

bool BLEManager::begin(
    const String &deviceName)
{
    NimBLEDevice::init(
        deviceName.c_str());

    m_server =
        NimBLEDevice::createServer();

    m_server->setCallbacks(
        new DeskBuddyServerCallbacks());

    m_service =
        m_server->createService(
            "12345678-1234-1234-1234-123456789001");

    // ----------------------------------
    // Device Name
    // ----------------------------------

    m_deviceNameCharacteristic =
        m_service->createCharacteristic(
            "12345678-1234-1234-1234-123456789002",
            NIMBLE_PROPERTY::READ |
                NIMBLE_PROPERTY::NOTIFY);

    // ----------------------------------
    // Emotion
    // ----------------------------------

    m_emotionCharacteristic =
        m_service->createCharacteristic(
            "12345678-1234-1234-1234-123456789003",
            NIMBLE_PROPERTY::READ |
                NIMBLE_PROPERTY::NOTIFY);

    // ----------------------------------
    // Happiness
    // ----------------------------------

    m_happinessCharacteristic =
        m_service->createCharacteristic(
            "12345678-1234-1234-1234-123456789004",
            NIMBLE_PROPERTY::READ |
                NIMBLE_PROPERTY::NOTIFY);

    // ----------------------------------
    // Energy
    // ----------------------------------

    m_energyCharacteristic =
        m_service->createCharacteristic(
            "12345678-1234-1234-1234-123456789005",
            NIMBLE_PROPERTY::READ |
                NIMBLE_PROPERTY::NOTIFY);

    // ----------------------------------
    // Sleepiness
    // ----------------------------------

    m_sleepinessCharacteristic =
        m_service->createCharacteristic(
            "12345678-1234-1234-1234-123456789006",
            NIMBLE_PROPERTY::READ |
                NIMBLE_PROPERTY::NOTIFY);

    // ----------------------------------
    // Frustration
    // ----------------------------------

    m_frustrationCharacteristic =
        m_service->createCharacteristic(
            "12345678-1234-1234-1234-123456789007",
            NIMBLE_PROPERTY::READ |
                NIMBLE_PROPERTY::NOTIFY);

    // ----------------------------------
    // Notification Input
    // ----------------------------------

    m_notificationInputCharacteristic =
        m_service->createCharacteristic(
            "12345678-1234-1234-1234-123456789008",
            NIMBLE_PROPERTY::READ |
                NIMBLE_PROPERTY::WRITE |
                NIMBLE_PROPERTY::WRITE_NR);

    m_notificationInputCharacteristic
        ->setValue("NONE");

    m_notificationInputCharacteristic
        ->setCallbacks(
            new NotificationInputCallback(
                &m_pendingNotification,
                &m_pendingCommand));

    // ----------------------------------
    // Initial Values
    // ----------------------------------

    m_deviceNameCharacteristic
        ->setValue(
            deviceName.c_str());

    m_emotionCharacteristic
        ->setValue("IDLE");

    m_happinessCharacteristic
        ->setValue("50");

    m_energyCharacteristic
        ->setValue("50");

    m_sleepinessCharacteristic
        ->setValue("50");

    m_frustrationCharacteristic
        ->setValue("0");

    // ----------------------------------
    // Start Service
    // ----------------------------------

    m_service->start();

    NimBLEAdvertising *advertising =
        NimBLEDevice::getAdvertising();

    advertising->setName(
        deviceName.c_str());

    advertising->addServiceUUID(
        "12345678-1234-1234-1234-123456789001");

    advertising->start();

    Serial.println(
        "BLE Started");

    Serial.println(
        "Advertising Started");

    return true;
}

// --------------------------------------------------
// Update
// --------------------------------------------------

void BLEManager::update()
{
}

// --------------------------------------------------
// State Updates
// --------------------------------------------------

void BLEManager::updateState(
    const DeskBuddyState &state)
{
    String emotion =
        emotionToString(
            state.currentEmotion);

    if (emotion != m_lastEmotion)
    {
        m_lastEmotion = emotion;

        m_emotionCharacteristic
            ->setValue(
                emotion.c_str());

        m_emotionCharacteristic
            ->notify();
    }

    if (state.happiness != m_lastHappiness)
    {
        m_lastHappiness =
            state.happiness;

        m_happinessCharacteristic
            ->setValue(
                String(
                    state.happiness)
                    .c_str());

        m_happinessCharacteristic
            ->notify();
    }

    if (state.energy != m_lastEnergy)
    {
        m_lastEnergy =
            state.energy;

        m_energyCharacteristic
            ->setValue(
                String(
                    state.energy)
                    .c_str());

        m_energyCharacteristic
            ->notify();
    }

    if (state.sleepiness !=
        m_lastSleepiness)
    {
        m_lastSleepiness =
            state.sleepiness;

        m_sleepinessCharacteristic
            ->setValue(
                String(
                    state.sleepiness)
                    .c_str());

        m_sleepinessCharacteristic
            ->notify();
    }

    if (state.frustration !=
        m_lastFrustration)
    {
        m_lastFrustration =
            state.frustration;

        m_frustrationCharacteristic
            ->setValue(
                String(
                    state.frustration)
                    .c_str());

        m_frustrationCharacteristic
            ->notify();
    }
}

// --------------------------------------------------
// Notification Bridge
// --------------------------------------------------

bool BLEManager::
    hasPendingNotification() const
{
    return m_pendingNotification !=
           NotificationType::NONE;
}

NotificationType
BLEManager::
    getPendingNotification()
{
    NotificationType result =
        m_pendingNotification;

    m_pendingNotification =
        NotificationType::NONE;

    return result;
}

// --------------------------------------------------
// Command Bridge
// --------------------------------------------------

bool BLEManager::
    hasPendingCommand() const
{
    return m_pendingCommand.type !=
           BLECommandType::NONE;
}

BLECommand BLEManager::
    getPendingCommand()
{
    BLECommand command =
        m_pendingCommand;

    m_pendingCommand =
        BLECommand();

    return command;
}