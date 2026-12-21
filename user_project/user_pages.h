#ifndef USER_PAGES_H
#define USER_PAGES_H

#include <Adafruit_ST7789.h>
#include <GFXcanvas16.h>

/**
 * @brief Example debug page showing display capabilities
 * @param display Reference to the Adafruit_ST7789 display object
 * @param canvas Reference to the GFXcanvas16 canvas object
 */
void showDebugPage(Adafruit_ST7789 &display, GFXcanvas16 &canvas);

/**
 * @brief Example page demonstrating text rendering
 * @param display Reference to the Adafruit_ST7789 display object
 * @param canvas Reference to the GFXcanvas16 canvas object
 */
void showExamplePage(Adafruit_ST7789 &display, GFXcanvas16 &canvas);

/**
 * @brief Register all user-defined pages in the platform registry
 * Call this once during initialization
 */
void register_user_pages();

#endif // USER_PAGES_H
