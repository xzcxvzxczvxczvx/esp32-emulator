#ifndef ADAFRUIT_NEOPIXEL_H
#define ADAFRUIT_NEOPIXEL_H

#include <cstdint>

class Adafruit_NeoPixel {
public:
    Adafruit_NeoPixel(uint16_t n, uint8_t p, uint8_t t) { }
    
    void begin() { }
    
    void show() { }
    
    void setPixelColor(uint16_t n, uint32_t c) { 
        // Dummy - just log if needed
    }
    
    uint32_t Color(uint8_t r, uint8_t g, uint8_t b) { 
        return ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
    }
};

#endif
