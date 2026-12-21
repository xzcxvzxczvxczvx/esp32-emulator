#include "Adafruit_GFX.h"
#include "Arduino.h"
#include "WiFi.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>

// DEBUG: Helper to reset rendering debug state
void debug_reset_render_state() {
    // For future use if needed
}

// ===== Adafruit_GFX constructor =====

Adafruit_GFX::Adafruit_GFX(int16_t w, int16_t h)
    : _width(w), _height(h),
      _cursorX(0), _cursorY(0),
      _textColor(0xFFFF), _textBg(0x0000),
      _textSize(1), _rotation(0),
      _gfxFont(nullptr), wrap(true), _cp437(false) {}

// ===== Adafruit_GFX text / transform methods =====

void Adafruit_GFX::setFont(const GFXfont *f) {
    _gfxFont = f;
}

void Adafruit_GFX::setRotation(uint8_t r) {
    _rotation = r & 3;
}

void Adafruit_GFX::setCursor(int16_t x, int16_t y) {
    _cursorX = x;
    _cursorY = y;
}

void Adafruit_GFX::setTextColor(uint16_t c) {
    _textColor = c;
}

void Adafruit_GFX::setTextColor(uint16_t c, uint16_t bg) {
    _textColor = c;
    _textBg = bg;
}

void Adafruit_GFX::setTextSize(uint8_t s) {
    _textSize = s;
}

void Adafruit_GFX::setTextSize(uint8_t sx, uint8_t sy) {
    // Store size for use in drawChar - for now we store max or just use sx
    _textSize = sx;
}

// ===== Adafruit_GFX drawing primitives =====

void Adafruit_GFX::startWrite() {}
void Adafruit_GFX::endWrite() {}

void Adafruit_GFX::writePixel(int16_t x, int16_t y, uint16_t color) {
    drawPixel(x, y, color);
}

void Adafruit_GFX::writeFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) {
    for (int16_t i = 0; i < h; ++i) {
        drawPixel(x, y + i, color);
    }
}

void Adafruit_GFX::writeFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) {
    for (int16_t i = 0; i < w; ++i) {
        drawPixel(x + i, y, color);
    }
}

void Adafruit_GFX::writeFillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
    for (int16_t yy = 0; yy < h; ++yy) {
        for (int16_t xx = 0; xx < w; ++xx) {
            drawPixel(x + xx, y + yy, color);
        }
    }
}

void Adafruit_GFX::writeLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color) {
    // Bresenham's line algorithm
    int16_t steep = abs(y1 - y0) > abs(x1 - x0);
    if (steep) {
        int16_t t = x0; x0 = y0; y0 = t;
        t = x1; x1 = y1; y1 = t;
    }

    if (x0 > x1) {
        int16_t t = x0; x0 = x1; x1 = t;
        t = y0; y0 = y1; y1 = t;
    }

    int16_t dx = x1 - x0;
    int16_t dy = abs(y1 - y0);
    int16_t err = dx / 2;
    int16_t ystep = (y0 < y1) ? 1 : -1;

    for (; x0 <= x1; x0++) {
        if (steep) {
            drawPixel(y0, x0, color);
        } else {
            drawPixel(x0, y0, color);
        }
        err -= dy;
        if (err < 0) {
            y0 += ystep;
            err += dx;
        }
    }
}

void Adafruit_GFX::drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) {
    startWrite();
    writeLine(x, y, x, y + h - 1, color);
    endWrite();
}

void Adafruit_GFX::drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) {
    startWrite();
    writeLine(x, y, x + w - 1, y, color);
    endWrite();
}

void Adafruit_GFX::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color) {
    writeLine(x0, y0, x1, y1, color);
}

void Adafruit_GFX::drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
    writeFastHLine(x, y, w, color);
    writeFastHLine(x, y + h - 1, w, color);
    writeFastVLine(x, y, h, color);
    writeFastVLine(x + w - 1, y, h, color);
}

void Adafruit_GFX::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
    startWrite();
    for (int16_t i = x; i < x + w; i++) {
        writeFastVLine(i, y, h, color);
    }
    endWrite();
}

void Adafruit_GFX::fillScreen(uint16_t color) {
    fillRect(0, 0, _width, _height, color);
}

// ===== Character / Font rendering =====

// Built-in 5x7 font data from glcdfont.c
#include "glcdfont.c"

void Adafruit_GFX::drawChar(int16_t x, int16_t y, unsigned char c,
                            uint16_t color, uint16_t bg, uint8_t size) {
    drawChar(x, y, c, color, bg, size, size);
}

void Adafruit_GFX::drawChar(int16_t x, int16_t y, unsigned char c,
                            uint16_t color, uint16_t bg, uint8_t size_x,
                            uint8_t size_y) {

    if (!_gfxFont) {  // Classic built-in 5x7 font
        if ((x >= _width) || (y >= _height) || ((x + 6 * size_x - 1) < 0) ||
            ((y + 8 * size_y - 1) < 0))
            return;

        if (!_cp437 && (c >= 176))
            c++;

        startWrite();
        for (int8_t i = 0; i < 5; i++) {
            uint8_t line = pgm_read_byte(&font[(c - 32) * 5 + i]);
            for (int8_t j = 0; j < 8; j++, line >>= 1) {
                if (line & 1) {
                    if (size_x == 1 && size_y == 1)
                        writePixel(x + i, y + j, color);
                    else
                        writeFillRect(x + i * size_x, y + j * size_y, size_x,
                                      size_y, color);
                } else if (bg != color) {
                    if (size_x == 1 && size_y == 1)
                        writePixel(x + i, y + j, bg);
                    else
                        writeFillRect(x + i * size_x, y + j * size_y, size_x,
                                      size_y, bg);
                }
            }
        }
        if (bg != color) {
            if (size_x == 1 && size_y == 1)
                writeFastVLine(x + 5, y, 8, bg);
            else
                writeFillRect(x + 5 * size_x, y, size_x, 8 * size_y, bg);
        }
        endWrite();

    } else {  // Custom proportional font
        uint8_t original_c = c;
        c -= (uint8_t)pgm_read_byte(&_gfxFont->first);
        const GFXglyph *glyph = pgm_read_glyph_ptr(_gfxFont, c);
        const uint8_t *bitmap = pgm_read_bitmap_ptr(_gfxFont);

        uint16_t bo = pgm_read_word(&glyph->bitmapOffset);
        uint8_t w = pgm_read_byte(&glyph->width), h = pgm_read_byte(&glyph->height);
        int8_t xo = (int8_t)pgm_read_byte(&glyph->xOffset),
                yo = (int8_t)pgm_read_byte(&glyph->yOffset);
        
        // DEBUG: Print glyph data for each character
        printf("  Glyph '%c' (0x%02X): bo=%u, w=%u, h=%u, xo=%d, yo=%d at screen(%d,%d)\n", 
               (original_c >= 32 && original_c < 127) ? original_c : '?', 
               original_c, bo, w, h, xo, yo, x, y);
        
        uint8_t xx, yy, bits = 0, bit = 0;
        int16_t xo16 = 0, yo16 = 0;

        if (size_x > 1 || size_y > 1) {
            xo16 = xo;
            yo16 = yo;
        }

        startWrite();
        for (yy = 0; yy < h; yy++) {
            for (xx = 0; xx < w; xx++) {
                if (!(bit++ & 7)) {
                    bits = pgm_read_byte(&bitmap[bo++]);
                }
                if (bits & 0x80) {
                    if (size_x == 1 && size_y == 1) {
                        writePixel(x + xo + xx, y + yo + yy, color);
                    } else {
                        writeFillRect(x + (xo16 + xx) * size_x, y + (yo16 + yy) * size_y,
                                      size_x, size_y, color);
                    }
                }
                bits <<= 1;
            }
        }
        endWrite();
    }
}

size_t Adafruit_GFX::write(uint8_t c) {
    if (!_gfxFont) {
        // Using built-in 5x7 font
        if (c == '\n') {
            printf("\n");
            _cursorX = 0;
            _cursorY += _textSize * 8;
        } else if (c != '\r') {
            if (wrap && ((_cursorX + _textSize * 6) > _width)) {
                printf("\n");
                _cursorX = 0;
                _cursorY += _textSize * 8;
            }
            drawChar(_cursorX, _cursorY, c, _textColor, _textBg, _textSize,
                     _textSize);
            _cursorX += _textSize * 6;
            printf("%c", c);
        }
    } else {
        // Using custom proportional font
        if (c == '\n') {
            printf("\n");
            _cursorX = 0;
            _cursorY += (int16_t)_textSize * (uint8_t)pgm_read_byte(&_gfxFont->yAdvance);
        } else if (c != '\r') {
            uint8_t first = pgm_read_byte(&_gfxFont->first);
            if ((c >= first) && (c <= (uint8_t)pgm_read_byte(&_gfxFont->last))) {
                const GFXglyph *glyph = pgm_read_glyph_ptr(_gfxFont, c - first);
                uint8_t w = pgm_read_byte(&glyph->width),
                        h = pgm_read_byte(&glyph->height);
                if ((w > 0) && (h > 0)) {
                    int16_t xo = (int8_t)pgm_read_byte(&glyph->xOffset);
                    if (wrap && ((_cursorX + _textSize * (xo + w)) > _width)) {
                        printf("\n");
                        _cursorX = 0;
                        _cursorY += (int16_t)_textSize *
                                    (uint8_t)pgm_read_byte(&_gfxFont->yAdvance);
                    }
                    drawChar(_cursorX, _cursorY, c, _textColor, _textBg, _textSize,
                             _textSize);
                }
                _cursorX += (uint8_t)pgm_read_byte(&glyph->xAdvance) * (int16_t)_textSize;
                printf("%c", c);
            }
        }
    }
    return 1;
}

void Adafruit_GFX::print(const char *s) {
    if (!s) return;
    while (*s) {
        write((uint8_t)*s++);
    }
}

void Adafruit_GFX::print(int v) {
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%d", v);
    print(buf);
}

void Adafruit_GFX::print(float v) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%.2f", v);
    print(buf);
}

void Adafruit_GFX::println(const char *s) {
    print(s);
    write('\n');
}

void Adafruit_GFX::println(int v) {
    print(v);
    write('\n');
}

void Adafruit_GFX::println(float v) {
    print(v);
    write('\n');
}

void Adafruit_GFX::getTextBounds(const char *string, int16_t x, int16_t y,
                                 int16_t *x1, int16_t *y1, uint16_t *w, uint16_t *h) {
    // Stub implementation
    if (x1) *x1 = x;
    if (y1) *y1 = y;
    if (w) *w = 0;
    if (h) *h = 0;
}

void Adafruit_GFX::charBounds(unsigned char c, int16_t *x, int16_t *y,
                              int16_t *minx, int16_t *miny, int16_t *maxx, int16_t *maxy) {
    // Stub implementation
}

// ===== GFXcanvas16 implementation =====

GFXcanvas16::GFXcanvas16(uint16_t w, uint16_t h, bool /*dummy*/)
    : Adafruit_GFX(w, h), _w(w), _h(h) {
    _buffer = new uint16_t[_w * _h];
    fillScreen(0x0000);
}

GFXcanvas16::~GFXcanvas16() {
    delete[] _buffer;
}

void GFXcanvas16::drawPixel(int16_t x, int16_t y, uint16_t color) {
    int16_t tx, ty;
    switch (_rotation) {
        case 0: tx = x; ty = y; break;
        case 1: tx = _w - 1 - y; ty = x; break;
        case 2: tx = _w - 1 - x; ty = _h - 1 - y; break;
        case 3: tx = y; ty = _h - 1 - x; break;
        default: tx = x; ty = y; break;
    }
    if (tx >= 0 && tx < _w && ty >= 0 && ty < _h) {
        _buffer[ty * _w + tx] = color;
    }
}

void GFXcanvas16::setRotation(uint8_t r) {
    // Apply offset to simulate hardware display.setRotation() from original esp32_base
    // Offset is configurable via setHardwareRotationOffset()
    _rotation = (r + _hardware_rotation_offset) & 3;
    switch (_rotation) {
        case 0: case 2:
            _width = _w;
            _height = _h;
            break;
        case 1: case 3:
            _width = _h;
            _height = _w;
            break;
    }
}

void GFXcanvas16::fillScreen(uint16_t color) {
    for (int i = 0; i < _w * _h; ++i) {
        _buffer[i] = color;
    }
}

uint16_t GFXcanvas16::getPixel(int16_t x, int16_t y) const {
    if (x >= 0 && x < _w && y >= 0 && y < _h) {
        return _buffer[y * _w + x];
    }
    return 0;
}

uint16_t GFXcanvas16::getRawPixel(int16_t x, int16_t y) const {
    return _buffer[y * _w + x];
}

void GFXcanvas16::drawFastRawVLine(int16_t x, int16_t y, int16_t h, uint16_t color) {
    for (int16_t i = 0; i < h; ++i) {
        _buffer[(y + i) * _w + x] = color;
    }
}

void GFXcanvas16::drawFastRawHLine(int16_t x, int16_t y, int16_t w, uint16_t color) {
    for (int16_t i = 0; i < w; ++i) {
        _buffer[y * _w + (x + i)] = color;
    }
}

void GFXcanvas16::drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) {
    Adafruit_GFX::writeFastVLine(x, y, h, color);
}

void GFXcanvas16::drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) {
    Adafruit_GFX::writeFastHLine(x, y, w, color);
}
