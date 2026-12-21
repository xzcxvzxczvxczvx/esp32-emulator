#ifndef _ADAFRUIT_GFX_OFFICIAL_H
#define _ADAFRUIT_GFX_OFFICIAL_H

#include <cstdint>
#include <cstddef>
#include <cstring>

// Forward declarations and compatibility macros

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

// GFX font structure
struct GFXglyph {
    uint16_t bitmapOffset;
    uint8_t width, height;
    uint8_t xAdvance;
    int8_t xOffset, yOffset;
};

struct GFXfont {
    const uint8_t *bitmap;
    const GFXglyph *glyph;
    uint8_t first, last;
    uint8_t yAdvance;
};

// Helper macros for reading font data
inline GFXglyph *pgm_read_glyph_ptr(const GFXfont *gfxFont, uint8_t c) {
#ifdef __AVR__
    return &(((GFXglyph *)pgm_read_pointer(&gfxFont->glyph))[c]);
#else
    return gfxFont->glyph + c;
#endif
}

inline uint8_t *pgm_read_bitmap_ptr(const GFXfont *gfxFont) {
#ifdef __AVR__
    return (uint8_t *)pgm_read_pointer(&gfxFont->bitmap);
#else
    return gfxFont->bitmap;
#endif
}

#ifndef min
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif

#ifndef _swap_int16_t
#define _swap_int16_t(a, b)                                                    \
    {                                                                          \
        int16_t t = a;                                                         \
        a = b;                                                                 \
        b = t;                                                                 \
    }
#endif

/// Core graphics class, provides drawing primitives
class Adafruit_GFX {
public:
    Adafruit_GFX(int16_t w, int16_t h);
    virtual ~Adafruit_GFX() {}

    // DRAWING API
    virtual void drawPixel(int16_t x, int16_t y, uint16_t color) = 0;

    // Transaction API - can be overridden for optimization
    virtual void startWrite(void);
    virtual void writePixel(int16_t x, int16_t y, uint16_t color);
    virtual void writeFillRect(int16_t x, int16_t y, int16_t w, int16_t h,
                               uint16_t color);
    virtual void writeFastVLine(int16_t x, int16_t y, int16_t h,
                                uint16_t color);
    virtual void writeFastHLine(int16_t x, int16_t y, int16_t w,
                                uint16_t color);
    virtual void writeLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1,
                           uint16_t color);
    virtual void endWrite(void);

    // CONTROL API
    virtual void setRotation(uint8_t r);
    virtual void invertDisplay(bool i);

    // BASIC DRAW API
    virtual void drawFastVLine(int16_t x, int16_t y, int16_t h,
                               uint16_t color);
    virtual void drawFastHLine(int16_t x, int16_t y, int16_t w,
                               uint16_t color);
    virtual void fillRect(int16_t x, int16_t y, int16_t w, int16_t h,
                          uint16_t color);
    virtual void fillScreen(uint16_t color);

    // OPTIONAL DRAW API
    virtual void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1,
                          uint16_t color);
    virtual void drawRect(int16_t x, int16_t y, int16_t w, int16_t h,
                          uint16_t color);

    // SHAPES
    void drawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color);
    void drawCircleHelper(int16_t x0, int16_t y0, int16_t r,
                          uint8_t cornername, uint16_t color);
    void fillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color);
    void fillCircleHelper(int16_t x0, int16_t y0, int16_t r, uint8_t corners,
                          int16_t delta, uint16_t color);

    void drawEllipse(int16_t x0, int16_t y0, int16_t rw, int16_t rh,
                     uint16_t color);
    void fillEllipse(int16_t x0, int16_t y0, int16_t rw, int16_t rh,
                     uint16_t color);

    void drawTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1,
                      int16_t x2, int16_t y2, uint16_t color);
    void fillTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1,
                      int16_t x2, int16_t y2, uint16_t color);

    void drawRoundRect(int16_t x0, int16_t y0, int16_t w, int16_t h,
                       int16_t radius, uint16_t color);
    void fillRoundRect(int16_t x0, int16_t y0, int16_t w, int16_t h,
                       int16_t radius, uint16_t color);

    // BITMAP / XBITMAP / GRAYSCALE / RGB BITMAP FUNCTIONS
    void drawBitmap(int16_t x, int16_t y, const uint8_t bitmap[], int16_t w,
                    int16_t h, uint16_t color);
    void drawBitmap(int16_t x, int16_t y, const uint8_t bitmap[], int16_t w,
                    int16_t h, uint16_t color, uint16_t bg);
    void drawBitmap(int16_t x, int16_t y, uint8_t *bitmap, int16_t w,
                    int16_t h, uint16_t color);
    void drawBitmap(int16_t x, int16_t y, uint8_t *bitmap, int16_t w,
                    int16_t h, uint16_t color, uint16_t bg);

    void drawXBitmap(int16_t x, int16_t y, const uint8_t bitmap[], int16_t w,
                     int16_t h, uint16_t color);

    void drawGrayscaleBitmap(int16_t x, int16_t y, const uint8_t bitmap[],
                             int16_t w, int16_t h);
    void drawGrayscaleBitmap(int16_t x, int16_t y, uint8_t *bitmap, int16_t w,
                             int16_t h);
    void drawGrayscaleBitmap(int16_t x, int16_t y, const uint8_t bitmap[],
                             const uint8_t mask[], int16_t w, int16_t h);
    void drawGrayscaleBitmap(int16_t x, int16_t y, uint8_t *bitmap,
                             uint8_t *mask, int16_t w, int16_t h);

    void drawRGBBitmap(int16_t x, int16_t y, const uint16_t bitmap[],
                       int16_t w, int16_t h);
    void drawRGBBitmap(int16_t x, int16_t y, uint16_t *bitmap, int16_t w,
                       int16_t h);
    void drawRGBBitmap(int16_t x, int16_t y, const uint16_t bitmap[],
                       const uint8_t mask[], int16_t w, int16_t h);
    void drawRGBBitmap(int16_t x, int16_t y, uint16_t *bitmap,
                       uint8_t *mask, int16_t w, int16_t h);

    // TEXT / FONT API
    void drawChar(int16_t x, int16_t y, unsigned char c, uint16_t color,
                  uint16_t bg, uint8_t size);
    void drawChar(int16_t x, int16_t y, unsigned char c, uint16_t color,
                  uint16_t bg, uint8_t size_x, uint8_t size_y);

    void getTextBounds(const char *string, int16_t x, int16_t y, int16_t *x1,
                       int16_t *y1, uint16_t *w, uint16_t *h);
    void getTextBounds(const char __attribute__((aligned(2))) * string,
                       int16_t x, int16_t y, int16_t *x1, int16_t *y1,
                       uint16_t *w, uint16_t *h);

    void setTextSize(uint8_t s);
    void setTextSize(uint8_t sx, uint8_t sy);
    void setFont(const GFXfont *f = NULL);

    // TEXT COLOR
    void setTextColor(uint16_t c);
    void setTextColor(uint16_t c, uint16_t bg);
    void setTextWrap(bool w);

    // ROTATION
    void cp437(bool x = true);

    // PRINTING
    virtual size_t write(uint8_t);
    void print(const char *str);
    void println(const char *str);

    // GETTERS
    int16_t width(void) const;
    int16_t height(void) const;
    uint8_t getRotation(void) const;
    int16_t getCursorX(void) const;
    int16_t getCursorY(void) const;

    // CURSOR CONTROL
    void setCursor(int16_t x, int16_t y);

protected:
    void charBounds(unsigned char c, int16_t *x, int16_t *y, int16_t *minx,
                    int16_t *miny, int16_t *maxx, int16_t *maxy);

    const int16_t WIDTH;   ///< This is the 'raw' display width
    const int16_t HEIGHT;  ///< This is the 'raw' display height

    int16_t _width;        ///< Display width as modified by rotation
    int16_t _height;       ///< Display height as modified by rotation
    int16_t cursor_x;      ///< x location to start print()ing text
    int16_t cursor_y;      ///< y location to start print()ing text
    uint16_t textcolor;    ///< 16-bit foreground color for print()
    uint16_t textbgcolor;  ///< 16-bit background color for print()
    uint8_t textsize_x;    ///< Desired magnification in X-axis of text
    uint8_t textsize_y;    ///< Desired magnification in Y-axis of text
    uint8_t rotation;      ///< Display rotation (0 thru 3)
    bool wrap;             ///< If set, 'wrap' text at right edge
    bool _cp437;           ///< If set, use CP437 charset
    GFXfont *gfxFont;      ///< Pointer to custom font
};

/// Button UI element
class Adafruit_GFX_Button {
public:
    Adafruit_GFX_Button(void);

    void initButton(Adafruit_GFX *gfx, int16_t x, int16_t y, uint16_t w,
                    uint16_t h, uint16_t outline, uint16_t fill,
                    uint16_t textcolor, char *label, uint8_t textsize);
    void initButton(Adafruit_GFX *gfx, int16_t x, int16_t y, uint16_t w,
                    uint16_t h, uint16_t outline, uint16_t fill,
                    uint16_t textcolor, char *label, uint8_t textsize_x,
                    uint8_t textsize_y);

    void initButtonUL(Adafruit_GFX *gfx, int16_t x1, int16_t y1, uint16_t w,
                      uint16_t h, uint16_t outline, uint16_t fill,
                      uint16_t textcolor, char *label, uint8_t textsize);
    void initButtonUL(Adafruit_GFX *gfx, int16_t x1, int16_t y1, uint16_t w,
                      uint16_t h, uint16_t outline, uint16_t fill,
                      uint16_t textcolor, char *label, uint8_t textsize_x,
                      uint8_t textsize_y);

    void drawButton(bool inverted = false);
    bool contains(int16_t x, int16_t y);
    void press(bool p);
    bool isPressed(void);
    bool justPressed();
    bool justReleased();

private:
    Adafruit_GFX *_gfx;
    int16_t _x1, _y1;
    uint16_t _w, _h;
    uint8_t _textsize_x, _textsize_y;
    uint16_t _outlinecolor, _fillcolor, _textcolor;
    char _label[10];
    bool currstate, laststate;
};

/// 16-bit canvas
class GFXcanvas16 : public Adafruit_GFX {
public:
    GFXcanvas16(uint16_t w, uint16_t h, bool allocate_buffer = true);
    ~GFXcanvas16(void);

    void drawPixel(int16_t x, int16_t y, uint16_t color);
    void fillScreen(uint16_t color);
    void byteSwap(void);

    void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color);
    void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color);

    uint16_t getPixel(int16_t x, int16_t y) const;
    uint16_t *getBuffer(void) const { return buffer; }

protected:
    uint16_t getRawPixel(int16_t x, int16_t y) const;
    void drawFastRawVLine(int16_t x, int16_t y, int16_t h, uint16_t color);
    void drawFastRawHLine(int16_t x, int16_t y, int16_t w, uint16_t color);

    uint16_t *buffer;
    bool buffer_owned;
};

#endif // _ADAFRUIT_GFX_OFFICIAL_H
