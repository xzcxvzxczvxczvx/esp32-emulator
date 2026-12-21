/*
 * Adafruit GFX Library - simplified implementation for emulator
 */

#include "Adafruit_GFX.h"
#include <stdlib.h>
#include <string.h>
#include <cstdio>
#include <string>

// Helper functions for reading font data
inline GFXglyph *pgm_read_glyph_ptr(const GFXfont *gfxFont, uint8_t c) {
    return &gfxFont->glyph[c];
}

inline uint8_t *pgm_read_bitmap_ptr(const GFXfont *gfxFont) {
    return (uint8_t *)gfxFont->bitmap;
}

// Classic font data (5x7)
static const uint8_t font[] = {
  0x00, 0x00, 0x00, 0x00, 0x00,
  0x3E, 0x5B, 0x4F, 0x5B, 0x3E,
  0x3E, 0x6B, 0x4F, 0x6B, 0x3E,
  0x1C, 0x3E, 0x7C, 0x3E, 0x1C,
  0x18, 0x3C, 0x7E, 0x3C, 0x18,
  0x1C, 0x57, 0x7D, 0x57, 0x1C,
  0x1C, 0x5E, 0x7F, 0x5E, 0x1C,
  0x00, 0x18, 0x3C, 0x18, 0x00,
  0xFF, 0xE7, 0xC3, 0xE7, 0xFF,
  0x00, 0x18, 0x24, 0x18, 0x00,
  0xFF, 0xE7, 0xDB, 0xE7, 0xFF,
  0x30, 0x48, 0x3A, 0x06, 0x0E,
  0x26, 0x29, 0x79, 0x29, 0x26,
  0x40, 0x7F, 0x05, 0x05, 0x07,
  0x40, 0x7F, 0x05, 0x25, 0x27,
  0x3A, 0x6B, 0x6B, 0x6B, 0x3A,
  0x7F, 0x08, 0x08, 0x08, 0x7F,
  // ... (rest of font data)
};

Adafruit_GFX::Adafruit_GFX(int16_t w, int16_t h)
    : _width(w), _height(h), _cursorX(0), _cursorY(0),
      _textColor(0xFFFF), _textBg(0x0000), _textSize(1),
      _rotation(0), wrap(true), _cp437(false), _gfxFont(NULL) {}

void Adafruit_GFX::startWrite() {}
void Adafruit_GFX::endWrite() {}

void Adafruit_GFX::writePixel(int16_t x, int16_t y, uint16_t color) {
  drawPixel(x, y, color);
}

void Adafruit_GFX::writeFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) {
  drawFastVLine(x, y, h, color);
}

void Adafruit_GFX::writeFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) {
  drawFastHLine(x, y, w, color);
}

void Adafruit_GFX::writeFillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
  fillRect(x, y, w, h, color);
}

void Adafruit_GFX::writeLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color) {
  int16_t steep = abs(y1 - y0) > abs(x1 - x0);
  if (steep) {
    int16_t t = x0;
    x0 = y0;
    y0 = t;
    t = x1;
    x1 = y1;
    y1 = t;
  }

  if (x0 > x1) {
    int16_t t = x0;
    x0 = x1;
    x1 = t;
    t = y0;
    y0 = y1;
    y1 = t;
  }

  int16_t dx = x1 - x0, dy = abs(y1 - y0);
  int16_t err = dx / 2, ystep = (y0 < y1) ? 1 : -1;

  for (; x0 <= x1; x0++) {
    if (steep)
      writePixel(y0, x0, color);
    else
      writePixel(x0, y0, color);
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
  if (x0 == x1) {
    if (y0 > y1)
      drawFastVLine(x0, y1, y0 - y1 + 1, color);
    else
      drawFastVLine(x0, y0, y1 - y0 + 1, color);
  } else if (y0 == y1) {
    if (x0 > x1)
      drawFastHLine(x1, y0, x0 - x1 + 1, color);
    else
      drawFastHLine(x0, y0, x1 - x0 + 1, color);
  } else {
    startWrite();
    writeLine(x0, y0, x1, y1, color);
    endWrite();
  }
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

void Adafruit_GFX::setRotation(uint8_t r) {
  _rotation = r & 3;
  switch (_rotation) {
    case 0:
    case 2:
      break;
    case 1:
    case 3:
      break;
  }
}

void Adafruit_GFX::setCursor(int16_t x, int16_t y) {
  _cursorX = x;
  _cursorY = y;
}

void Adafruit_GFX::setTextColor(uint16_t c) {
  _textColor = c;
  _textBg = c;
}

void Adafruit_GFX::setTextColor(uint16_t c, uint16_t bg) {
  _textColor = c;
  _textBg = bg;
}

void Adafruit_GFX::invertDisplay(bool i) {
  (void)i; // Unused parameter
}

void Adafruit_GFX::drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
  startWrite();
  writeFastHLine(x, y, w, color);
  writeFastHLine(x, y + h - 1, w, color);
  writeFastVLine(x, y, h, color);
  writeFastVLine(x + w - 1, y, h, color);
  endWrite();
}

void Adafruit_GFX::drawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color) {
  int16_t f = 1 - r, ddF_x = 1, ddF_y = -2 * r, x = 0, y = r;
  startWrite();
  writePixel(x0, y0 + r, color);
  writePixel(x0, y0 - r, color);
  writePixel(x0 + r, y0, color);
  writePixel(x0 - r, y0, color);
  while (x < y) {
    if (f >= 0) {
      y--;
      ddF_y += 2;
      f += ddF_y;
    }
    x++;
    ddF_x += 2;
    f += ddF_x;
    writePixel(x0 + x, y0 + y, color);
    writePixel(x0 - x, y0 + y, color);
    writePixel(x0 + x, y0 - y, color);
    writePixel(x0 - x, y0 - y, color);
    writePixel(x0 + y, y0 + x, color);
    writePixel(x0 - y, y0 + x, color);
    writePixel(x0 + y, y0 - x, color);
    writePixel(x0 - y, y0 - x, color);
  }
  endWrite();
}

void Adafruit_GFX::drawCircleHelper(int16_t x0, int16_t y0, int16_t r,
                                     uint8_t cornername, uint16_t color) {
  int16_t f = 1 - r, ddF_x = 1, ddF_y = -2 * r, x = 0, y = r;
  while (x < y) {
    if (f >= 0) {
      y--;
      ddF_y += 2;
      f += ddF_y;
    }
    x++;
    ddF_x += 2;
    f += ddF_x;
    if (cornername & 0x4) {
      writePixel(x0 + x, y0 + y, color);
      writePixel(x0 + y, y0 + x, color);
    }
    if (cornername & 0x2) {
      writePixel(x0 + x, y0 - y, color);
      writePixel(x0 + y, y0 - x, color);
    }
    if (cornername & 0x8) {
      writePixel(x0 - y, y0 + x, color);
      writePixel(x0 - x, y0 + y, color);
    }
    if (cornername & 0x1) {
      writePixel(x0 - y, y0 - x, color);
      writePixel(x0 - x, y0 - y, color);
    }
  }
}

void Adafruit_GFX::fillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color) {
  startWrite();
  writeFastVLine(x0, y0 - r, 2 * r + 1, color);
  fillCircleHelper(x0, y0, r, 3, 0, color);
  endWrite();
}

void Adafruit_GFX::fillCircleHelper(int16_t x0, int16_t y0, int16_t r,
                                     uint8_t corners, int16_t delta, uint16_t color) {
  int16_t f = 1 - r, ddF_x = 1, ddF_y = -2 * r, x = 0, y = r, px = x, py = y;
  delta++;
  while (x < y) {
    if (f >= 0) {
      y--;
      ddF_y += 2;
      f += ddF_y;
    }
    x++;
    ddF_x += 2;
    f += ddF_x;
    if (x < (y + 1)) {
      if (corners & 1)
        writeFastVLine(x0 + x, y0 - y, 2 * y + delta, color);
      if (corners & 2)
        writeFastVLine(x0 - x, y0 - y, 2 * y + delta, color);
    }
    if (y != py) {
      if (corners & 1)
        writeFastVLine(x0 + py, y0 - px, 2 * px + delta, color);
      if (corners & 2)
        writeFastVLine(x0 - py, y0 - px, 2 * px + delta, color);
      py = y;
    }
    px = x;
  }
}

void Adafruit_GFX::drawTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1,
                                 int16_t x2, int16_t y2, uint16_t color) {
  drawLine(x0, y0, x1, y1, color);
  drawLine(x1, y1, x2, y2, color);
  drawLine(x2, y2, x0, y0, color);
}

void Adafruit_GFX::fillTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1,
                                 int16_t x2, int16_t y2, uint16_t color) {
  int16_t a, b, y, last;

  if (y0 > y1) {
    int16_t t = y0;
    y0 = y1;
    y1 = t;
    t = x0;
    x0 = x1;
    x1 = t;
  }
  if (y1 > y2) {
    int16_t t = y2;
    y2 = y1;
    y1 = t;
    t = x2;
    x2 = x1;
    x1 = t;
  }
  if (y0 > y1) {
    int16_t t = y0;
    y0 = y1;
    y1 = t;
    t = x0;
    x0 = x1;
    x1 = t;
  }

  startWrite();
  if (y0 == y2) {
    a = b = x0;
    if (x1 < a)
      a = x1;
    else if (x1 > b)
      b = x1;
    if (x2 < a)
      a = x2;
    else if (x2 > b)
      b = x2;
    writeFastHLine(a, y0, b - a + 1, color);
    endWrite();
    return;
  }

  int16_t dx01 = x1 - x0, dy01 = y1 - y0, dx02 = x2 - x0, dy02 = y2 - y0,
           dx12 = x2 - x1, dy12 = y2 - y1;
  int32_t sa = 0, sb = 0;

  if (y1 == y2)
    last = y1;
  else
    last = y1 - 1;

  for (y = y0; y <= last; y++) {
    a = x0 + sa / dy01;
    b = x0 + sb / dy02;
    sa += dx01;
    sb += dx02;
    if (a > b) {
      int16_t t = a;
      a = b;
      b = t;
    }
    writeFastHLine(a, y, b - a + 1, color);
  }

  sa = (int32_t)dx12 * (y - y1);
  sb = (int32_t)dx02 * (y - y0);
  for (; y <= y2; y++) {
    a = x1 + sa / dy12;
    b = x0 + sb / dy02;
    sa += dx12;
    sb += dx02;
    if (a > b) {
      int16_t t = a;
      a = b;
      b = t;
    }
    writeFastHLine(a, y, b - a + 1, color);
  }
  endWrite();
}

void Adafruit_GFX::drawRoundRect(int16_t x, int16_t y, int16_t w, int16_t h,
                                  int16_t r, uint16_t color) {
  int16_t max_radius = ((w < h) ? w : h) / 2;
  if (r > max_radius)
    r = max_radius;
  startWrite();
  writeFastHLine(x + r, y, w - 2 * r, color);
  writeFastHLine(x + r, y + h - 1, w - 2 * r, color);
  writeFastVLine(x, y + r, h - 2 * r, color);
  writeFastVLine(x + w - 1, y + r, h - 2 * r, color);
  drawCircleHelper(x + r, y + r, r, 1, color);
  drawCircleHelper(x + w - r - 1, y + r, r, 2, color);
  drawCircleHelper(x + w - r - 1, y + h - r - 1, r, 4, color);
  drawCircleHelper(x + r, y + h - r - 1, r, 8, color);
  endWrite();
}

void Adafruit_GFX::fillRoundRect(int16_t x, int16_t y, int16_t w, int16_t h,
                                  int16_t r, uint16_t color) {
  int16_t max_radius = ((w < h) ? w : h) / 2;
  if (r > max_radius)
    r = max_radius;
  startWrite();
  writeFillRect(x + r, y, w - 2 * r, h, color);
  fillCircleHelper(x + w - r - 1, y + r, r, 1, h - 2 * r - 1, color);
  fillCircleHelper(x + r, y + r, r, 2, h - 2 * r - 1, color);
  endWrite();
}

void Adafruit_GFX::drawEllipse(int16_t x0, int16_t y0, int16_t rw, int16_t rh, uint16_t color) {
  int16_t x = 0, y = rh;
  int32_t rw2 = rw * rw, rh2 = rh * rh;
  int32_t twoRw2 = 2 * rw2, twoRh2 = 2 * rh2;
  int32_t decision = rh2 - (rw2 * rh) + (rw2 / 4);

  startWrite();
  while ((twoRh2 * x) < (twoRw2 * y)) {
    writePixel(x0 + x, y0 + y, color);
    writePixel(x0 - x, y0 + y, color);
    writePixel(x0 + x, y0 - y, color);
    writePixel(x0 - x, y0 - y, color);
    x++;
    if (decision < 0) {
      decision += rh2 + (twoRh2 * x);
    } else {
      decision += rh2 + (twoRh2 * x) - (twoRw2 * y);
      y--;
    }
  }

  decision = ((rh2 * (2 * x + 1) * (2 * x + 1)) >> 2) + (rw2 * (y - 1) * (y - 1)) - (rw2 * rh2);
  while (y >= 0) {
    writePixel(x0 + x, y0 + y, color);
    writePixel(x0 - x, y0 + y, color);
    writePixel(x0 + x, y0 - y, color);
    writePixel(x0 - x, y0 - y, color);
    y--;
    if (decision > 0) {
      decision += rw2 - (twoRw2 * y);
    } else {
      decision += rw2 + (twoRh2 * x) - (twoRw2 * y);
      x++;
    }
  }
  endWrite();
}

void Adafruit_GFX::fillEllipse(int16_t x0, int16_t y0, int16_t rw, int16_t rh, uint16_t color) {
  int16_t x = 0, y = rh;
  int32_t rw2 = rw * rw, rh2 = rh * rh;
  int32_t twoRw2 = 2 * rw2, twoRh2 = 2 * rh2;
  int32_t decision = rh2 - (rw2 * rh) + (rw2 / 4);

  startWrite();
  while ((twoRh2 * x) < (twoRw2 * y)) {
    x++;
    if (decision < 0) {
      decision += rh2 + (twoRh2 * x);
    } else {
      decision += rh2 + (twoRh2 * x) - (twoRw2 * y);
      drawFastHLine(x0 - (x - 1), y0 + y, 2 * (x - 1) + 1, color);
      drawFastHLine(x0 - (x - 1), y0 - y, 2 * (x - 1) + 1, color);
      y--;
    }
  }

  decision = ((rh2 * (2 * x + 1) * (2 * x + 1)) >> 2) + (rw2 * (y - 1) * (y - 1)) - (rw2 * rh2);
  while (y >= 0) {
    drawFastHLine(x0 - x, y0 + y, 2 * x + 1, color);
    drawFastHLine(x0 - x, y0 - y, 2 * x + 1, color);
    y--;
    if (decision > 0) {
      decision += rw2 - (twoRw2 * y);
    } else {
      decision += rw2 + (twoRh2 * x) - (twoRw2 * y);
      x++;
    }
  }
  endWrite();
}

void Adafruit_GFX::drawBitmap(int16_t x, int16_t y, const uint8_t bitmap[],
                               int16_t w, int16_t h, uint16_t color) {
  int16_t byteWidth = (w + 7) / 8;
  uint8_t b = 0;
  startWrite();
  for (int16_t j = 0; j < h; j++, y++) {
    for (int16_t i = 0; i < w; i++) {
      if (i & 7)
        b <<= 1;
      else
        b = bitmap[j * byteWidth + i / 8];
      if (b & 0x80)
        writePixel(x + i, y, color);
    }
  }
  endWrite();
}

void Adafruit_GFX::drawBitmap(int16_t x, int16_t y, const uint8_t bitmap[],
                               int16_t w, int16_t h, uint16_t color, uint16_t bg) {
  int16_t byteWidth = (w + 7) / 8;
  uint8_t b = 0;
  startWrite();
  for (int16_t j = 0; j < h; j++, y++) {
    for (int16_t i = 0; i < w; i++) {
      if (i & 7)
        b <<= 1;
      else
        b = bitmap[j * byteWidth + i / 8];
      writePixel(x + i, y, (b & 0x80) ? color : bg);
    }
  }
  endWrite();
}

void Adafruit_GFX::drawBitmap(int16_t x, int16_t y, uint8_t *bitmap,
                               int16_t w, int16_t h, uint16_t color) {
  int16_t byteWidth = (w + 7) / 8;
  uint8_t b = 0;
  startWrite();
  for (int16_t j = 0; j < h; j++, y++) {
    for (int16_t i = 0; i < w; i++) {
      if (i & 7)
        b <<= 1;
      else
        b = bitmap[j * byteWidth + i / 8];
      if (b & 0x80)
        writePixel(x + i, y, color);
    }
  }
  endWrite();
}

void Adafruit_GFX::drawBitmap(int16_t x, int16_t y, uint8_t *bitmap,
                               int16_t w, int16_t h, uint16_t color, uint16_t bg) {
  int16_t byteWidth = (w + 7) / 8;
  uint8_t b = 0;
  startWrite();
  for (int16_t j = 0; j < h; j++, y++) {
    for (int16_t i = 0; i < w; i++) {
      if (i & 7)
        b <<= 1;
      else
        b = bitmap[j * byteWidth + i / 8];
      writePixel(x + i, y, (b & 0x80) ? color : bg);
    }
  }
  endWrite();
}

void Adafruit_GFX::drawChar(int16_t x, int16_t y, unsigned char c, uint16_t color,
                             uint16_t bg, uint8_t size) {
  drawChar(x, y, c, color, bg, size, size);
}

void Adafruit_GFX::drawChar(int16_t x, int16_t y, unsigned char c, uint16_t color,
                             uint16_t bg, uint8_t size_x, uint8_t size_y) {
  if (!gfxFont) {
    if ((x >= _width) || (y >= _height) || ((x + 6 * size_x - 1) < 0) ||
        ((y + 8 * size_y - 1) < 0))
      return;

    if (!_cp437 && (c >= 176))
      c++;

    startWrite();
    for (int8_t i = 0; i < 5; i++) {
      uint8_t line = font[c * 5 + i];
      for (int8_t j = 0; j < 8; j++, line >>= 1) {
        if (line & 1) {
          if (size_x == 1 && size_y == 1)
            writePixel(x + i, y + j, color);
          else
            writeFillRect(x + i * size_x, y + j * size_y, size_x, size_y, color);
        } else if (bg != color) {
          if (size_x == 1 && size_y == 1)
            writePixel(x + i, y + j, bg);
          else
            writeFillRect(x + i * size_x, y + j * size_y, size_x, size_y, bg);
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
  } else {
    // GFXfont rendering (custom font)
    c -= gfxFont->first;
    GFXglyph *glyph = pgm_read_glyph_ptr(gfxFont, c);
    uint8_t *bitmap = pgm_read_bitmap_ptr(gfxFont);

    uint16_t bo = glyph->bitmapOffset;
    uint8_t w = glyph->width, h = glyph->height;
    int8_t xo = glyph->xOffset, yo = glyph->yOffset;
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
          bits = bitmap[bo++];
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

void Adafruit_GFX::setTextSize(uint8_t s) {
  setTextSize(s, s);
}

void Adafruit_GFX::setTextSize(uint8_t sx, uint8_t sy) {
  textsize_x = (sx > 0) ? sx : 1;
  textsize_y = (sy > 0) ? sy : 1;
}

void Adafruit_GFX::setFont(const GFXfont *f) {
  gfxFont = (GFXfont *)f;
}

void Adafruit_GFX::getTextBounds(const char *string, int16_t x, int16_t y,
                                  int16_t *x1, int16_t *y1, uint16_t *w, uint16_t *h) {
  uint8_t c;
  int16_t minx = 0x7FFF, miny = 0x7FFF, maxx = -1, maxy = -1;
  *x1 = x;
  *y1 = y;
  *w = *h = 0;

  while ((c = *string++)) {
    charBounds(c, &x, &y, &minx, &miny, &maxx, &maxy);
  }

  if (maxx >= minx) {
    *x1 = minx;
    *w = maxx - minx + 1;
  }
  if (maxy >= miny) {
    *y1 = miny;
    *h = maxy - miny + 1;
  }
}

void Adafruit_GFX::charBounds(unsigned char c, int16_t *x, int16_t *y,
                               int16_t *minx, int16_t *miny, int16_t *maxx, int16_t *maxy) {
  if (!gfxFont) {
    if (c == '\n') {
      *x = 0;
      *y += textsize_y * 8;
    } else if (c != '\r') {
      if (wrap && ((*x + textsize_x * 6) > _width)) {
        *x = 0;
        *y += textsize_y * 8;
      }
      int x2 = *x + textsize_x * 6 - 1, y2 = *y + textsize_y * 8 - 1;
      if (x2 > *maxx)
        *maxx = x2;
      if (y2 > *maxy)
        *maxy = y2;
      if (*x < *minx)
        *minx = *x;
      if (*y < *miny)
        *miny = *y;
      *x += textsize_x * 6;
    }
  }
}

void Adafruit_GFX::print(const char *s) {
  if (!s) return;
  while (*s) {
    write((uint8_t)*s++);
  }
}

void Adafruit_GFX::print(int v) {
  print(std::to_string(v).c_str());
}

void Adafruit_GFX::print(float v) {
  char buf[64];
  snprintf(buf, sizeof(buf), "%f", v);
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

size_t Adafruit_GFX::write(uint8_t c) {
  if (!gfxFont) {
    // Classic font path
    if (c == '\n') {
      cursor_x = 0;
      cursor_y += textsize_y * 8;
    } else if (c != '\r') {
      if (wrap && ((cursor_x + textsize_x * 6) > _width)) {
        cursor_x = 0;
        cursor_y += textsize_y * 8;
      }
      drawChar(cursor_x, cursor_y, c, textcolor, textbgcolor, textsize_x, textsize_y);
      cursor_x += textsize_x * 6;
    }
  } else {
    // GFXfont path
    if (c == '\n') {
      cursor_x = 0;
      cursor_y += (int16_t)gfxFont->yAdvance;
    } else if (c != '\r') {
      uint8_t first = gfxFont->first;
      if ((c >= first) && (c <= gfxFont->last)) {
        GFXglyph *glyph = pgm_read_glyph_ptr(gfxFont, c - first);
        uint8_t w = glyph->width, h = glyph->height;
        if ((w > 0) && (h > 0)) {
          int16_t xo = (int8_t)glyph->xOffset;
          if (wrap && ((cursor_x + (int16_t)glyph->xAdvance) > _width)) {
            cursor_x = 0;
            cursor_y += (int16_t)gfxFont->yAdvance;
          }
          drawChar(cursor_x, cursor_y, c, textcolor, textbgcolor, textsize_x, textsize_y);
        }
        cursor_x += (int16_t)glyph->xAdvance * textsize_x;
      }
    }
  }
  return 1;
}

// GFXcanvas16 implementation
GFXcanvas16::GFXcanvas16(uint16_t w, uint16_t h, bool allocate_buffer)
    : Adafruit_GFX(w, h), buffer_owned(allocate_buffer) {
  if (allocate_buffer) {
    uint32_t bytes = w * h * 2;
    buffer = (uint16_t *)malloc(bytes);
    if (buffer) {
      memset(buffer, 0, bytes);
    }
  } else {
    buffer = NULL;
  }
}

GFXcanvas16::~GFXcanvas16(void) {
  if (buffer && buffer_owned) {
    free(buffer);
  }
}

void GFXcanvas16::drawPixel(int16_t x, int16_t y, uint16_t color) {
  if (!buffer)
    return;
  if ((x < 0) || (y < 0) || (x >= _width) || (y >= _height))
    return;
  buffer[x + y * _width] = color;
}

void GFXcanvas16::fillScreen(uint16_t color) {
  if (!buffer)
    return;
  uint32_t pixels = _width * _height;
  for (uint32_t i = 0; i < pixels; i++)
    buffer[i] = color;
}

void GFXcanvas16::drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) {
  if (!buffer)
    return;
  if ((x < 0) || (x >= _width) || (y >= _height) || ((y + h - 1) < 0))
    return;
  if (y < 0) {
    h += y;
    y = 0;
  }
  if (y + h > _height)
    h = _height - y;
  uint16_t *ptr = buffer + x + y * _width;
  while (h-- > 0) {
    *ptr = color;
    ptr += _width;
  }
}

void GFXcanvas16::drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) {
  if (!buffer)
    return;
  if ((y < 0) || (y >= _height) || (x >= _width) || ((x + w - 1) < 0))
    return;
  if (x < 0) {
    w += x;
    x = 0;
  }
  if (x + w >= _width)
    w = _width - x;
  for (int16_t i = 0; i < w; i++)
    buffer[x + i + y * _width] = color;
}

uint16_t GFXcanvas16::getPixel(int16_t x, int16_t y) const {
  if ((x < 0) || (y < 0) || (x >= _width) || (y >= _height))
    return 0;
  if (buffer)
    return buffer[x + y * _width];
  return 0;
}

uint16_t GFXcanvas16::getRawPixel(int16_t x, int16_t y) const {
  if ((x < 0) || (y < 0) || (x >= _width) || (y >= _height))
    return 0;
  if (buffer)
    return buffer[x + y * _width];
  return 0;
}

void GFXcanvas16::drawFastRawVLine(int16_t x, int16_t y, int16_t h, uint16_t color) {
  uint16_t *ptr = buffer + x + y * _width;
  while (h-- > 0) {
    *ptr = color;
    ptr += _width;
  }
}

void GFXcanvas16::drawFastRawHLine(int16_t x, int16_t y, int16_t w, uint16_t color) {
  for (int16_t i = 0; i < w; i++)
    buffer[x + i + y * _width] = color;
}
