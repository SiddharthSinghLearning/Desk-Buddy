#include "Display/DisplayManager.h"

DisplayManager::DisplayManager()
    : display(U8G2_R0, U8X8_PIN_NONE)
{
}

void DisplayManager::begin()
{
    display.begin();
}

void DisplayManager::clear()
{
    display.clearBuffer();
}

void DisplayManager::send()
{
    display.sendBuffer();
}

U8G2_SH1106_128X64_NONAME_F_HW_I2C& DisplayManager::getDisplay()
{
    return display;
}