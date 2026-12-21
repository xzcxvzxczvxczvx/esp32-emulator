#ifndef MOCKS_H
#define MOCKS_H

#include <cstdint>
#include <cstring>

// Include the real Adafruit_GFX and related classes from mocks folder
#include "Adafruit_GFX.h"
#include "GFXcanvas16.h"
#include "Adafruit_ST7789.h"
#include "Adafruit_MAX17048.h"
#include "Adafruit_NeoPixel.h"

// Global button state
extern bool button_d0_pressed;
extern bool button_d1_pressed;
extern bool button_d2_pressed;

// ===== Button Functions =====
inline void buttonSetup() { }

inline void swapPages(uint8_t &current_page, uint8_t num_pages) {
    if (button_d0_pressed) {
        current_page++;
        if (current_page > num_pages) current_page = 1;
        button_d0_pressed = false;
    }
}

inline void swapOrientation(uint8_t &orientation) {
    if (button_d1_pressed) {
        orientation = (orientation == 1) ? 3 : 1;
        button_d1_pressed = false;
    }
}

// ===== Display Functions =====
inline void displaySetup(Adafruit_ST7789 &display, GFXcanvas16 &canvas, const void *font) { }
inline void neopixelSetup(Adafruit_NeoPixel &neopixel, uint8_t brightness) { }
inline void batterySetup(Adafruit_MAX17048 &battery) { }
inline void refreshDisplay(Adafruit_ST7789 &display, GFXcanvas16 &canvas) { }
inline void wifiSetup(const char *ssid, const char *pass) { }

#endif
