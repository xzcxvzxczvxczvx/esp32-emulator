#pragma once

// Shim to declare globals that display_pages.cpp expects
// Pulled in via Adafruit_ST7789.h

#include "GFXcanvas16.h"
#include "Adafruit_MAX17048.h"
#include "Adafruit_ST77XX.h"

// Declare globals that display_pages.cpp uses
extern GFXcanvas16 canvas;
extern uint8_t orientation;
extern Adafruit_MAX17048 battery;
