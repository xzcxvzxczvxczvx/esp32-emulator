#pragma once

#include <cstdint>
#include "Adafruit_GFX.h"  // This defines GFXglyph and GFXfont

extern const GFXfont FreeMono9pt7b;

// Helper to get font pointer
inline const void* get_FreeMono9pt7b_font() {
    return &FreeMono9pt7b;
}
