#include "platform_interface.h"
#include <Fonts/FreeMono9pt7b.h>
#include <iostream>
#include <cstring>

/**
 * @brief Default emulator implementations for platform abstraction
 * These provide dummy data for testing the display frontend
 */

// ============================================================================
// DATA SOURCE IMPLEMENTATIONS
// ============================================================================

const char* emulator_get_ip() {
    return "192.168.1.100";
}

float emulator_get_battery_voltage() {
    return 4.2f;
}

uint8_t emulator_get_battery_percent() {
    return 85;
}

void emulator_platform_log(const char* msg) {
    std::cout << "[LOG] " << msg << std::endl;
}

// Function pointers (initialized to emulator defaults)
GetIPAddress_t platform_get_ip = &emulator_get_ip;
GetBatteryVoltage_t platform_get_battery_voltage = &emulator_get_battery_voltage;
GetBatteryPercent_t platform_get_battery_percent = &emulator_get_battery_percent;
PlatformLog_t platform_log = &emulator_platform_log;

// ============================================================================
// SENSOR REGISTRY IMPLEMENTATION
// ============================================================================

static std::map<std::string, SensorReader_t> g_sensor_registry;

void platform_register_sensor(const std::string& sensor_name, SensorReader_t reader) {
    g_sensor_registry[sensor_name] = reader;
    platform_log((std::string("Registered sensor: ") + sensor_name).c_str());
}

float platform_get_sensor(const std::string& sensor_name) {
    auto it = g_sensor_registry.find(sensor_name);
    if (it != g_sensor_registry.end()) {
        return it->second();
    }
    platform_log((std::string("Sensor not found: ") + sensor_name).c_str());
    return 0.0f;
}

// Default sensor implementations
float emulator_get_humidity() { return 45.0f; }
float emulator_get_temperature() { return 22.5f; }

// ============================================================================
// FONT REGISTRY IMPLEMENTATION
// ============================================================================

static std::map<std::string, FontGetter_t> g_font_registry;

void platform_register_font(const std::string& font_name, FontGetter_t getter) {
    g_font_registry[font_name] = getter;
    platform_log((std::string("Registered font: ") + font_name).c_str());
}

const void* platform_get_font(const std::string& font_name) {
    auto it = g_font_registry.find(font_name);
    if (it != g_font_registry.end()) {
        return it->second();
    }
    platform_log((std::string("Font not found: ") + font_name).c_str());
    return nullptr;
}

// Default font implementations
const void* emulator_get_font_none() { return nullptr; }

const void* emulator_get_font_mono9pt7b() {
    return get_FreeMono9pt7b_font();
}

// ============================================================================
// PAGE REGISTRY IMPLEMENTATION
// ============================================================================

static std::map<std::string, PageRenderer_t> g_page_registry;

void platform_register_page(const std::string& page_name, PageRenderer_t renderer) {
    g_page_registry[page_name] = renderer;
    platform_log((std::string("Registered page: ") + page_name).c_str());
}

PageRenderer_t platform_get_page(const std::string& page_name) {
    auto it = g_page_registry.find(page_name);
    if (it != g_page_registry.end()) {
        return it->second;
    }
    platform_log((std::string("Page not found: ") + page_name).c_str());
    return nullptr;
}

// ============================================================================
// INPUT BUTTON IMPLEMENTATIONS
// ============================================================================

bool emulator_button_a() { return false; }
bool emulator_button_b() { return false; }
bool emulator_button_c() { return false; }

// Function pointers (initialized to emulator defaults)
ButtonReader_t platform_button_a = &emulator_button_a;
ButtonReader_t platform_button_b = &emulator_button_b;
ButtonReader_t platform_button_c = &emulator_button_c;

static std::map<std::string, ButtonReader_t> g_button_registry;

void platform_register_button(const std::string& button_name, ButtonReader_t reader) {
    g_button_registry[button_name] = reader;
    platform_log((std::string("Registered button: ") + button_name).c_str());
}

ButtonReader_t platform_get_button(const std::string& button_name) {
    auto it = g_button_registry.find(button_name);
    if (it != g_button_registry.end()) {
        return it->second;
    }
    platform_log((std::string("Button not found: ") + button_name).c_str());
    return nullptr;
}

// ============================================================================
// INITIALIZATION
// ============================================================================

void platform_interface_init() {
    // Register default sensors
    platform_register_sensor("humidity", &emulator_get_humidity);
    platform_register_sensor("temperature", &emulator_get_temperature);
    
    // Register default fonts
    platform_register_font("none", &emulator_get_font_none);
    platform_register_font("mono9pt7b", &emulator_get_font_mono9pt7b);
    
    // Register default buttons
    platform_register_button("button_a", &emulator_button_a);
    platform_register_button("button_b", &emulator_button_b);
    platform_register_button("button_c", &emulator_button_c);
    
    platform_log("Platform interface initialized");
}

