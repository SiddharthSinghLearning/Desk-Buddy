#include <Arduino.h>

#include "Display/DisplayManager.h"
#include "Display/FaceRenderer.h"
#include "Display/NotificationRenderer.h"
#include "Display/TimeRenderer.h"

#include "Animation/AnimationEngine.h"

#include "Emotion/EmotionManager.h"
#include "Emotion/MoodEmotionMapper.h"
#include "Emotion/MoodSystem.h"

#include "Input/TouchManager.h"
#include "Input/InteractionManager.h"

#include "Core/PreferencesManager.h"
#include "Core/IdentityManager.h"
#include "Core/DeskBuddyState.h"

#include "Connectivity/ConnectivityManager.h"

#include "Notification/NotificationManager.h"

#include "Display/WeatherRenderer.h"

#include "LED/LEDManager.h"
#include "Buzzer/BuzzerManager.h"

#include "Memory/MemorySystem.h"
#include "Core/PersonalityEngine.h"

#include "Display/BootRenderer.h"

#include "Core/ResetManager.h"
#include "Display/ResetRenderer.h"

#include "Haptics/HapticManager.h"

// --------------------------------------------------
// Global Objects
// --------------------------------------------------

DisplayManager displayManager;

FaceRenderer faceRenderer(
    displayManager);

NotificationRenderer notificationRenderer(
    displayManager);

TimeRenderer timeRenderer(
    displayManager);

BootRenderer bootRenderer(displayManager);

AnimationEngine animationEngine;

EmotionManager emotionManager;

TouchManager touchManager(4);

MoodSystem moodSystem;

DeskBuddyState deskBuddyState;

ConnectivityManager connectivityManager;

HapticManager hapticManager(5);

InteractionManager interactionManager(
    moodSystem,
    emotionManager,
    deskBuddyState,
    connectivityManager,
    hapticManager);

MoodEmotionMapper moodEmotionMapper;

PreferencesManager preferencesManager;

IdentityManager identityManager(
    preferencesManager);

NotificationManager notificationManager;

WeatherRenderer weatherRenderer(
    displayManager);

LEDManager ledManager;

BuzzerManager buzzerManager;

MemorySystem memorySystem;

PersonalityEngine personalityEngine(
    moodSystem,
    emotionManager,
    moodEmotionMapper,
    memorySystem,
    buzzerManager);

ResetManager resetManager;
ResetRenderer resetRenderer(resetManager);

// --------------------------------------------------
// Setup
// --------------------------------------------------

void setup()
{
    randomSeed(micros());

    Serial.begin(115200);

    Serial.println(
        "DeskBuddy Booted");

    displayManager.begin();

    touchManager.begin();

    ledManager.begin();

    preferencesManager.begin();

    identityManager.begin();

    buzzerManager.begin();

    hapticManager.begin();

    memorySystem.begin(moodEmotionMapper);

    personalityEngine.begin();

    Serial.println();
    Serial.println(
        "===== IDENTITY TEST =====");

    Serial.print(
        "Device Name: ");

    Serial.println(
        identityManager.getDeviceName());

    Serial.print(
        "Unique ID: ");

    Serial.println(
        identityManager.getUniqueID());

    Serial.println(
        "=========================");

    connectivityManager.begin(
        "DeskBuddy");

    resetManager.begin();
}

// --------------------------------------------------
// Loop
// --------------------------------------------------

void loop()
{
    // ----------------------------------
    // Core Systems Update
    // ----------------------------------

    ResetState resetState = resetManager.update();


    if (resetState == ResetState::ARMED)
    {
        resetRenderer.render(displayManager.getDisplay());
        return;
    }

    touchManager.update();

    moodSystem.update();

    emotionManager.update();

    connectivityManager.update();

    notificationManager.update();

    hapticManager.update();

    // ----------------------------------
    // Notification Bridge
    // ----------------------------------

    static bool lastNotificationActive = false;

    bool notificationActive =
        notificationManager.hasActiveNotification();

    if (lastNotificationActive && !notificationActive)
    {
        buzzerManager.stopNotification();
    }

    lastNotificationActive = notificationActive;

    if (connectivityManager.hasPendingNotification())
    {
        NotificationType type =
            connectivityManager.getPendingNotification();

        notificationManager.showNotification(type);

        buzzerManager.playNotificationSound(type);
    }

    // Stop call ring when notification clears
    static bool wasNotificationActive = false;
    bool isNotificationActive = notificationManager.hasActiveNotification();

    if (wasNotificationActive && !isNotificationActive)
    {
        buzzerManager.stopNotification();
    }

    wasNotificationActive = isNotificationActive;

    // ----------------------------------
    // Gesture Handling
    // ----------------------------------

    GestureType gesture =
        touchManager.getGesture();

    if (gesture != GestureType::NONE)
    {
        memorySystem.recordTouch();
        buzzerManager.playGestureSound(gesture);
    }

    interactionManager.handleGesture(
        gesture);

    // ----------------------------------
    // Emotion Determination
    // ----------------------------------

    Emotion baseEmotion =
        moodEmotionMapper
            .determineEmotion(
                moodSystem);

    emotionManager.setBaseEmotion(
        baseEmotion);

    // ----------------------------------
    // Emotion Sound
    // ----------------------------------

    static Emotion lastEmotion = Emotion::IDLE;

    Emotion currentEmotion =
        emotionManager.getCurrentEmotion();

    if (currentEmotion != lastEmotion)
    {
        buzzerManager.playEmotionSound(currentEmotion);
        lastEmotion = currentEmotion;
    }

    // ----------------------------------
    // DeskBuddy State Sync
    // ----------------------------------

    deskBuddyState.currentEmotion =
        emotionManager
            .getCurrentEmotion();

    deskBuddyState.happiness =
        moodSystem.getHappiness();

    deskBuddyState.energy =
        moodSystem.getEnergy();

    deskBuddyState.sleepiness =
        moodSystem.getSleepiness();

    deskBuddyState.frustration =
        moodSystem.getFrustration();

    // ----------------------------------
    // Time Screen Timeout
    // ----------------------------------

    if (
        deskBuddyState.displayMode ==
            DisplayMode::TIME ||

        deskBuddyState.displayMode ==
            DisplayMode::WEATHER)
    {
        if (millis() -
                deskBuddyState
                    .displayModeStartTime >=
            5000)
        {
            deskBuddyState.displayMode =
                DisplayMode::FACE;
        }
    }

    // ----------------------------------
    // Connectivity Update (4 Hz)
    // ----------------------------------

    static unsigned long
        lastConnectivityUpdate = 0;

    if (millis() -
            lastConnectivityUpdate >=
        250)
    {
        lastConnectivityUpdate =
            millis();

        connectivityManager
            .updateState(
                deskBuddyState);
    }

    // --------------------------------------------------
    // SYSTEM DEBUG DASHBOARD
    // --------------------------------------------------

    static unsigned long lastDebugPrint = 0;

    if (millis() - lastDebugPrint >= 5000)
    {
        lastDebugPrint = millis();

        Serial.println();
        Serial.println("==============================================================");
        Serial.println("                  BUDDY SYSTEM DASHBOARD");
        Serial.println("==============================================================");

        // ---------------- MOOD ----------------

        Serial.println("[MOOD]");
        Serial.printf(" Happiness   : %3d\n", moodSystem.getHappiness());
        Serial.printf(" Energy      : %3d\n", moodSystem.getEnergy());
        Serial.printf(" Sleepiness  : %3d\n", moodSystem.getSleepiness());
        Serial.printf(" Frustration : %3d\n", moodSystem.getFrustration());

        // ---------------- EMOTION ----------------

        Serial.println();
        Serial.println("[EMOTION]");

        const char *emotionName = "UNKNOWN";

        switch (emotionManager.getCurrentEmotion())
        {
        case Emotion::IDLE:
            emotionName = "IDLE";
            break;
        case Emotion::HAPPY:
            emotionName = "HAPPY";
            break;
        case Emotion::EXCITED:
            emotionName = "EXCITED";
            break;
        case Emotion::SAD:
            emotionName = "SAD";
            break;
        case Emotion::ANGRY:
            emotionName = "ANGRY";
            break;
        case Emotion::SLEEPY:
            emotionName = "SLEEPY";
            break;
        case Emotion::THINKING:
            emotionName = "THINKING";
            break;
        case Emotion::SURPRISED:
            emotionName = "SURPRISED";
            break;
        case Emotion::LOVE:
            emotionName = "LOVE";
            break;
        }

        Serial.printf(" Current Emotion : %s\n", emotionName);

        // ---------------- MEMORY ----------------

        Serial.println();
        Serial.println("[MEMORY]");

        Serial.printf(" Happiness Bias      : %+d\n",
                      memorySystem.getHappinessBias());

        Serial.printf(" Energy Bias         : %+d\n",
                      memorySystem.getEnergyBias());

        Serial.printf(" Ignored Days        : %d\n",
                      memorySystem.getIgnoredDaysStreak());

        Serial.printf(" Touches This Week   : %d\n",
                      memorySystem.getTouchCountThisWeek());

        Serial.println();
        Serial.print(" Touch Pin State     : ");
        Serial.println(digitalRead(32));

        // ---------------- PERSONALITY ----------------

        float happinessLean =
            (memorySystem.getHappinessBias() / 20.0f) * 0.10f;

        float energyLean =
            (memorySystem.getEnergyBias() / 10.0f) * 0.10f;

        Serial.println();
        Serial.println("[PERSONALITY]");

        Serial.printf(" Happiness Lean : %+0.3f\n", happinessLean);
        Serial.printf(" Energy Lean    : %+0.3f\n", energyLean);

        // ---------------- NOTIFICATION ----------------

        Serial.println();
        Serial.println("[NOTIFICATIONS]");

        if (notificationManager.hasActiveNotification())
        {
            const char *type = "UNKNOWN";

            switch (notificationManager.getNotificationType())
            {
            case NotificationType::CALL:
                type = "CALL";
                break;

            case NotificationType::MESSAGE:
                type = "MESSAGE";
                break;

            case NotificationType::NOTIFICATION:
                type = "NOTIFICATION";
                break;

            default:
                break;
            }

            Serial.printf(" Active : YES (%s)\n", type);
        }
        else
        {
            Serial.println(" Active : NO");
        }

        Serial.println();
        Serial.printf(" Uptime : %.1f sec\n", millis() / 1000.0f);

        Serial.println("==============================================================");
        Serial.println();
    }

    // ----------------------------------
    // Animation Update
    // ----------------------------------

    animationEngine.setCurrentEmotion(
        emotionManager
            .getCurrentEmotion());

    animationEngine.update();

    // ----------------------------------
    // LED Sync
    // ----------------------------------
    //
    // Mirrors the exact same state main.cpp is about to
    // render to the OLED, in the same priority order
    // (notification > display mode > emotion). LEDManager
    // never derives this itself.

    ledManager.setState(
        emotionManager.getCurrentEmotion(),
        deskBuddyState.displayMode,
        notificationManager.hasActiveNotification(),
        notificationManager.getNotificationType());

    ledManager.update();

    buzzerManager.update();

    memorySystem.update(moodEmotionMapper);

    // ----------------------------------
    // Render
    // ----------------------------------

    if (notificationManager
            .hasActiveNotification())
    {
        notificationRenderer.draw(
            notificationManager
                .getNotificationType());
    }
    else if (
        deskBuddyState.displayMode ==
        DisplayMode::TIME)
    {
        timeRenderer.draw(
            connectivityManager
                .getTimeString(),

            connectivityManager
                .getDateString());
    }
    else if (
        deskBuddyState.displayMode ==
        DisplayMode::WEATHER)
    {
        weatherRenderer.draw(
            connectivityManager
                .getWeather());
    }
    else if (!animationEngine.bootFinished())
    {
        bootRenderer.draw(animationEngine);
    }
    else
    {
        faceRenderer.drawFace(
            emotionManager
                .getCurrentEmotion(),

            animationEngine
                .getEyeOpenness(),

            animationEngine
                .getFaceOffsetX(),

            animationEngine
                .getFaceOffsetY());
    }
}