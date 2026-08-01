#pragma once

#include <U8g2lib.h>
#include "Core/ResetManager.h"

// --------------------------------------------------
// ResetRenderer
// --------------------------------------------------
//
// Draws the factory reset countdown screen.
// Completely independent -- only called from main.cpp
// when ResetManager state is ARMED.
//
// Layout:
//
//   ┌────────────────────────────────┐
//   │        FACTORY RESET          │  y=14  (bold)
//   │   Press again to confirm      │  y=28  (small)
//   │                               │
//   │            18                 │  y=48  (large countdown)
//   │  [████████░░░░░░░░░░░░░░░░░]  │  y=58  (progress bar)
//   └────────────────────────────────┘

class ResetRenderer
{
public:
    ResetRenderer(ResetManager& resetManager);

    void render(U8G2& display);

private:
    ResetManager& m_resetManager;
};