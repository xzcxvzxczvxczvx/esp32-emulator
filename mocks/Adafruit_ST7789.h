#ifndef ADAFRUIT_ST7789_H
#define ADAFRUIT_ST7789_H

#include <cstdint>
#include "display_simulator.h"
#include "Adafruit_GFX.h"
#include "Adafruit_ST77XX.h"
#include "esp32_globals_shim.h"

extern class DisplaySimulator *g_display_sim;

class Adafruit_ST7789 : public Adafruit_GFX {
public:
    Adafruit_ST7789(int8_t cs, int8_t dc, int8_t rst) 
        : Adafruit_GFX(240, 135) { }
    
    void begin(uint32_t freq = 0) { }
    void setRotation(uint8_t x) { }
    void drawPixel(int16_t x, int16_t y, uint16_t color) { 
        if (g_display_sim) g_display_sim->drawPixel(x, y, color);
    }
    void writePixel(int16_t x, int16_t y, uint16_t color) { 
        if (g_display_sim) g_display_sim->drawPixel(x, y, color);
    }
    void writeFillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) { 
        if (g_display_sim) g_display_sim->fillRect(x, y, w, h, color);
    }
    void fillScreen(uint16_t color) { 
        if (g_display_sim) g_display_sim->clear(color);
    }
};

#endif
