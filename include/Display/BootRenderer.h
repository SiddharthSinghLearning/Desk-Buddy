#pragma once

#include "Animation/AnimationEngine.h"
#include "Display/DisplayManager.h"

class BootRenderer
{
public:
    explicit BootRenderer(DisplayManager& displayManager);

    void draw(AnimationEngine& animation);

private:
    DisplayManager& m_displayManager;
};