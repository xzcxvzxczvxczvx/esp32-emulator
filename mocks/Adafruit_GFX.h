#pragma once
#include <cstdint>
#include <string>
#include <cstddef>

// Program memory read macros for desktop (just dereference pointers)
#ifndef pgm_read_byte
#define pgm_read_byte(addr) (*(const unsigned char *)(addr))
#endif

#ifndef pgm_read_word
#define pgm_read_word(addr) (*(const unsigned short *)(addr))
#endif

#ifndef pgm_read_dword
#define pgm_read_dword(addr) (*(const unsigned long *)(addr))
#endif

#if !defined(__INT_MAX__) || (__INT_MAX__ > 0xFFFF)
#define pgm_read_pointer(addr) ((void *)pgm_read_dword(addr))
#else
#define pgm_read_pointer(addr) ((void *)pgm_read_word(addr))
#endif

// Ensure struct packing matches Arduino/AVR (no padding)
#ifdef _MSC_VER
#pragma pack(push, 1)
#endif

// Forward declarations
struct GFXglyph {
    uint16_t bitmapOffset;
    uint8_t  width;
    uint8_t  height;
    uint8_t  xAdvance;
    int8_t   xOffset;
    int8_t   yOffset;
};

struct GFXfont {
    const uint8_t  *bitmap;
    const GFXglyph *glyph;
    uint8_t first;
    uint8_t last;
    uint8_t yAdvance;
};

#ifdef _MSC_VER
#pragma pack(pop)
#endif

// Helper functions for reading font data
inline const GFXglyph *pgm_read_glyph_ptr(const GFXfont *gfxFont, uint8_t c) {
    return gfxFont->glyph + c;
}

inline const uint8_t *pgm_read_bitmap_ptr(const GFXfont *gfxFont) {
    return gfxFont->bitmap;
}

class Adafruit_GFX {
public:
    Adafruit_GFX(int16_t w, int16_t h);

    // Text API
    void print(const char *s);
    void print(int v);
    void print(float v);
    void print(const std::string &s) { print(s.c_str()); }

    void println(const char *s);
    void println(int v);
    void println(float v);
    void println(const std::string &s) { println(s.c_str()); }

    // Text/transform setters
    void setFont(const GFXfont *f);
    void setRotation(uint8_t r);
    void setCursor(int16_t x, int16_t y);
    void setTextColor(uint16_t c);
    void setTextColor(uint16_t c, uint16_t bg);
    void setTextSize(uint8_t s);
    void setTextSize(uint8_t sx, uint8_t sy);

    // Character writing
    size_t write(uint8_t c);
    virtual void drawChar(int16_t x, int16_t y, unsigned char c, uint16_t color,
                          uint16_t bg, uint8_t size);
    virtual void drawChar(int16_t x, int16_t y, unsigned char c, uint16_t color,
                          uint16_t bg, uint8_t size_x, uint8_t size_y);

    // Drawing primitives
    virtual void drawPixel(int16_t x, int16_t y, uint16_t color) = 0;
    virtual void startWrite();
    virtual void endWrite();
    virtual void writePixel(int16_t x, int16_t y, uint16_t color);
    virtual void writeFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color);
    virtual void writeFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color);
    virtual void writeFillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    virtual void writeLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color);

    virtual void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color);
    virtual void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color);
    virtual void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color);
    virtual void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    virtual void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    virtual void fillScreen(uint16_t color);

    // Color utility
    static uint16_t color565(uint8_t r, uint8_t g, uint8_t b) {
        return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
    }

    void getTextBounds(const char *string, int16_t x, int16_t y,
                      int16_t *x1, int16_t *y1, uint16_t *w, uint16_t *h);
    void charBounds(unsigned char c, int16_t *x, int16_t *y,
                   int16_t *minx, int16_t *miny, int16_t *maxx, int16_t *maxy);

protected:
    int16_t _width, _height;
    int16_t _cursorX, _cursorY;
    uint16_t _textColor, _textBg;
    uint8_t _textSize;
    uint8_t _rotation;
    const GFXfont *_gfxFont;
    bool wrap, _cp437;
};

class GFXcanvas16 : public Adafruit_GFX {
public:
    GFXcanvas16(uint16_t w, uint16_t h, bool dummy = false);
    ~GFXcanvas16();

    void drawPixel(int16_t x, int16_t y, uint16_t color) override;
    void fillScreen(uint16_t color) override;
    void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) override;
    void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) override;
    
    // Override setRotation to swap logical width/height
    void setRotation(uint8_t r);
    
    // Configure hardware rotation offset (e.g., 3 for display.setRotation(3))
    void setHardwareRotationOffset(uint8_t offset) { _hardware_rotation_offset = offset; }
    
    uint16_t *getBuffer() { return _buffer; }
    uint16_t getPixel(int16_t x, int16_t y) const;
    uint16_t getRawPixel(int16_t x, int16_t y) const;
    void drawFastRawVLine(int16_t x, int16_t y, int16_t h, uint16_t color);
    void drawFastRawHLine(int16_t x, int16_t y, int16_t w, uint16_t color);

private:
    int16_t _w, _h;        // Raw buffer dimensions (never change)
    uint16_t *_buffer;
    uint8_t _hardware_rotation_offset = 0;  // Hardware display rotation to simulate
};
