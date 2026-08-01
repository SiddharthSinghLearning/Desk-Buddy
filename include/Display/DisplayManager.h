#pragma once

#include <U8g2lib.h>

class DisplayManager
{
public:
    DisplayManager();

    void begin();

    void clear();

    void send();

    U8G2_SH1106_128X64_NONAME_F_HW_I2C& getDisplay();

private:
    U8G2_SH1106_128X64_NONAME_F_HW_I2C display;
};