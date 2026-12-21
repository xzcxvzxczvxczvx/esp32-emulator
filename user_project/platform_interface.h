#ifndef PLATFORM_INTERFACE_H
#define PLATFORM_INTERFACE_H

#include <cstdint>
#include <map>
#include <string>
#include <functional>

/**
 * @brief Platform abstraction layer for complete hardware independence
 * Allows swapping emulator mocks with real MCU implementations at runtime
 * Users can register custom sensors, pages, fonts, and inputs
 */

// ============================================================================
// DATA SOURCES (Battery, IP, etc.)
// ============================================================================

typedef const char* (*GetIPAddress_t)();
typedef float (*GetBatteryVoltage_t)();
typedef uint8_t (*GetBatteryPercent_t)();
typedef void (*PlatformLog_t)(const char*);

extern GetIPAddress_t platform_get_ip;
extern GetBatteryVoltage_t platform_get_battery_voltage;
extern GetBatteryPercent_t platform_get_battery_percent;
extern PlatformLog_t platform_log;

// Default emulator implementations
const char* emulator_get_ip();
float emulator_get_battery_voltage();
uint8_t emulator_get_battery_percent();
void emulator_platform_log(const char* msg);

// ============================================================================
// EXTENSIBLE SENSOR REGISTRY
// ============================================================================

typedef float (*SensorReader_t)();

/**
 * @brief Register a custom sensor that can be read by pages
 * @param sensor_name Name to identify sensor (e.g., "temperature", "humidity")
 * @param reader Function that returns the sensor value
 */
void platform_register_sensor(const std::string& sensor_name, SensorReader_t reader);

/**
 * @brief Read a sensor value by name
 * @param sensor_name Name of sensor to read
 * @return Sensor value, or 0.0f if sensor not found
 */
float platform_get_sensor(const std::string& sensor_name);

// Default sensors
float emulator_get_humidity();
float emulator_get_temperature();

// ============================================================================
// EXTENSIBLE FONT REGISTRY
// ============================================================================

typedef const void* (*FontGetter_t)();

/**
 * @brief Register a custom font that pages can use
 * @param font_name Name to identify font (e.g., "mono9", "serif12")
 * @param getter Function that returns pointer to GFXfont struct
 */
void platform_register_font(const std::string& font_name, FontGetter_t getter);

/**
 * @brief Get a font by name
 * @param font_name Name of font to retrieve
 * @return Pointer to GFXfont struct, or NULL if not found
 */
const void* platform_get_font(const std::string& font_name);

// Default fonts
const void* emulator_get_font_none();
const void* emulator_get_font_mono9pt7b();

// ============================================================================
// EXTENSIBLE PAGE REGISTRY
// ============================================================================

class GFXcanvas16;
class Adafruit_ST7789;

typedef void (*PageRenderer_t)(Adafruit_ST7789&, GFXcanvas16&);

/**
 * @brief Register a custom page renderer
 * @param page_name Name to identify page
 * @param renderer Function to render the page
 */
void platform_register_page(const std::string& page_name, PageRenderer_t renderer);

/**
 * @brief Get a page renderer by name
 * @param page_name Name of page to retrieve
 * @return Pointer to renderer function, or NULL if not found
 */
PageRenderer_t platform_get_page(const std::string& page_name);

// ============================================================================
// INPUT ABSTRACTION
// ============================================================================

typedef bool (*ButtonReader_t)();

extern ButtonReader_t platform_button_a;  // Primary button (e.g., page next)
extern ButtonReader_t platform_button_b;  // Secondary button (e.g., rotate)
extern ButtonReader_t platform_button_c;  // Tertiary button (e.g., refresh)

// Default emulator implementations
bool emulator_button_a();
bool emulator_button_b();
bool emulator_button_c();

/**
 * @brief Register a custom button reader
 * @param button_name Name of button (e.g., "select", "rotate", "refresh")
 * @param reader Function that returns button state
 */
void platform_register_button(const std::string& button_name, ButtonReader_t reader);

/**
 * @brief Get a button reader by name
 * @param button_name Name of button to retrieve
 * @return Pointer to button reader, or NULL if not found
 */
ButtonReader_t platform_get_button(const std::string& button_name);

/**
 * @brief Initialize the platform interface with default implementations
 * Must be called once at program startup before using platform functions
 */
void platform_interface_init();

#endif // PLATFORM_INTERFACE_H

