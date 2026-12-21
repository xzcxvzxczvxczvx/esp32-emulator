#include "display_simulator.h"
#include <SDL3/SDL.h>
#include <iostream>
#include <fstream>
#include <cstdio>
#include <cstdint>
#include <map>
#include <string>
#include <functional>
#include "Adafruit_ST7789.h"
#include "GFXcanvas16.h"
#include "Adafruit_MAX17048.h"
#include "Adafruit_NeoPixel.h"
#include "Arduino.h"
#include "WiFi.h"
#include "Adafruit_ST77XX.h"
#include "user_pages.h"
#include "platform_interface.h"

// JSON library for configuration
#include <nlohmann/json.hpp>
using json = nlohmann::json;

// Debug helper (defined in Adafruit_GFX_impl.cpp)
extern void debug_reset_render_state();

// Global display simulator instance
DisplaySimulator *g_display_sim = nullptr;

// Global canvas, battery, and orientation for display_pages (initialized after config load)
GFXcanvas16 *g_canvas = nullptr;
Adafruit_MAX17048 battery;
Adafruit_ST7789 display(-1, -1, -1);
uint8_t orientation = 0;

// Button state
bool button_d0_pressed = false;
bool button_d1_pressed = false;
bool button_d0_was_pressed = false;  // Track previous state
bool button_d1_was_pressed = false;  // Track previous state
bool button_r_pressed = false;       // Refresh button
bool button_r_was_pressed = false;

// Mock function stubs
void displaySetup(Adafruit_ST7789 &display, GFXcanvas16 &canvas, const void *font) { }
void neopixelSetup(Adafruit_NeoPixel &neopixel, uint8_t brightness) { }
void batterySetup(Adafruit_MAX17048 &battery) { }
void refreshDisplay(Adafruit_ST7789 &display, GFXcanvas16 &canvas) { }
void wifiSetup(const char *ssid, const char *pass) { }
void buttonSetup() { }

// Expected constants
constexpr const char* WIFI_SSID = "TEST";
constexpr const char* WIFI_PASS = "TEST";

int main(int argc, char *argv[]) {
    // Initialize platform interface with default emulator implementations
    platform_interface_init();

    // Load configuration from JSON file using nlohmann/json
    json config;
    std::ifstream config_file("config.json");
    
    if (!config_file.is_open()) {
        std::cerr << "Warning: config.json not found, using defaults" << std::endl;
        // Set defaults
        config["display"]["width"] = 240;
        config["display"]["height"] = 135;
        config["display"]["hardware_rotation_offset"] = 3;
        config["pages"] = json::array();
        config["pages"].push_back({{"id", 1}, {"name", "debug"}, {"function", "showDebugPage"}, {"rotation", true}});
        config["pages"].push_back({{"id", 2}, {"name", "example"}, {"function", "showExamplePage"}, {"rotation", false}});
    } else {
        try {
            config_file >> config;
            config_file.close();
        } catch (const std::exception& e) {
            std::cerr << "Failed to parse config.json: " << e.what() << std::endl;
            return 1;
        }
    }

    // Extract configuration with safe defaults
    uint16_t display_width = config["display"].value("width", 240);
    uint16_t display_height = config["display"].value("height", 135);
    uint8_t hardware_rotation_offset = config["display"].value("hardware_rotation_offset", 3);

    std::cout << "Loaded config: " << display_width << "x" << display_height << " display" << std::endl;
    std::cout << "Hardware rotation offset: " << (int)hardware_rotation_offset << std::endl;

    // Create canvas with config dimensions
    g_canvas = new GFXcanvas16(display_width, display_height);
    g_canvas->setHardwareRotationOffset(hardware_rotation_offset);

    // Create display simulator with config dimensions
    DisplaySimulator sim(display_width, display_height);
    g_display_sim = &sim;

    if (!sim.init()) {
        std::cerr << "Failed to initialize display simulator" << std::endl;
        delete g_canvas;
        return 1;
    }

    // Create mock objects
    Adafruit_ST7789 display(10, 9, 8);   // CS, DC, RST (dummy pins)
    Adafruit_NeoPixel neopixel(1, 40, 0);

    // Setup
    display.begin();
    neopixel.begin();
    battery.begin();

    // Register all user pages
    register_user_pages();

    // Display state
    uint8_t current_page = 1;
    uint8_t current_orientation = 1;
    uint8_t last_page = 255;  // Initialize to invalid so first draw happens
    uint8_t num_pages = config["pages"].size();
    bool refresh_now = false;

    std::cout << "ESP32 Emulator started" << std::endl;
    std::cout << "Keys: D=Page Swap, O=Orientation, R=Refresh, Q=Quit" << std::endl;

    // Test: Draw a simple pattern to verify rendering works
    // std::cout << "Drawing test pattern..." << std::endl;
    // canvas.fillScreen(0x0000);  // Black
    // canvas.fillRect(10, 10, 100, 100, 0xF800);  // Red rectangle
    // canvas.fillRect(120, 10, 100, 100, 0x07E0);  // Green rectangle
    // 
    // // Copy and render test pattern
    // uint16_t *canvas_buf = canvas.getBuffer();
    // uint16_t *sim_buf = sim.getBuffer();
    // for (int i = 0; i < 240 * 320; i++) {
    //     sim_buf[i] = canvas_buf[i];
    // }
    // sim.present();
    // std::cout << "Test pattern rendered, press any key to continue..." << std::endl;
    // SDL_Delay(2000);  // Show test pattern for 2 seconds

    // Main loop
    while (sim.isRunning()) {
        // Handle input
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                sim.handleEvents();
                goto exit_loop;
            } else if (event.type == SDL_EVENT_KEY_DOWN) {
                std::cout << "Key pressed: " << event.key.key << std::endl;
                switch (event.key.key) {
                    case SDLK_D:
                        button_d0_pressed = true;
                        break;
                    case SDLK_O:
                        button_d1_pressed = true;
                        break;
                    case SDLK_R:
                        button_r_pressed = true;
                        break;
                    case SDLK_Q:
                        goto exit_loop;
                    default:
                        break;
                }
            } else if (event.type == SDL_EVENT_KEY_UP) {
                std::cout << "Key released: " << event.key.key << std::endl;
                switch (event.key.key) {
                    case SDLK_D:
                        button_d0_pressed = false;
                        break;
                    case SDLK_O:
                        button_d1_pressed = false;
                        break;
                    case SDLK_R:
                        button_r_pressed = false;
                        break;
                    default:
                        break;
                }
            }
        }

        // Edge detection: only trigger on rising edge (false -> true)
        bool d0_rising_edge = button_d0_pressed && !button_d0_was_pressed;
        bool d1_rising_edge = button_d1_pressed && !button_d1_was_pressed;
        bool r_rising_edge = button_r_pressed && !button_r_was_pressed;

        if (d0_rising_edge) {
            current_page++;
            if (current_page > num_pages) current_page = 1;
            std::cout << "D pressed - page now " << (int)current_page << std::endl;
        }
        if (d1_rising_edge) {
            // Match original esp32_base: cycle 1→2→3→4→1
            current_orientation = (current_orientation % 4) + 1;
            std::cout << "O pressed - orientation now " << (int)current_orientation << std::endl;
            refresh_now = true;  // Force redraw with new orientation
        }
        if (r_rising_edge) {
            std::cout << "R pressed - refreshing display" << std::endl;
            refresh_now = true;
        }

        // Update button states for next frame
        button_d0_was_pressed = button_d0_pressed;
        button_d1_was_pressed = button_d1_pressed;
        button_r_was_pressed = button_r_pressed;

        // Render display page only when page changes or refresh requested
        if (current_page != last_page || refresh_now) {
            printf("\n=== PAGE %u RENDER ===\n", current_page);
            debug_reset_render_state();
            // Clear canvas only when redrawing
            g_canvas->fillScreen(0x0000);
            
            // Find page configuration
            bool page_found = false;
            bool page_rotation = true;  // Default: allow rotation
            std::string page_function = "";
            
            if (config.contains("pages") && config["pages"].is_array()) {
                for (const auto& page : config["pages"]) {
                    if (page.contains("id") && page["id"] == current_page) {
                        page_found = true;
                        page_function = page.value("function", "");
                        page_rotation = page.value("rotation", true);
                        break;
                    }
                }
            }
            
            if (page_found && !page_function.empty()) {
                // Set rotation if enabled for this page
                if (page_rotation) {
                    g_canvas->setRotation(current_orientation);
                } else {
                    g_canvas->setRotation(1);  // Default rotation
                }
                
                // Get page renderer from registry
                PageRenderer_t renderer = platform_get_page(page_function);
                if (renderer != nullptr) {
                    renderer(display, *g_canvas);
                } else {
                    std::cerr << "Error: Page function '" << page_function << "' not registered" << std::endl;
                    g_canvas->setTextColor(ST77XX_WHITE);
                    g_canvas->setCursor(0, 20);
                    g_canvas->println("Error: Function");
                    g_canvas->println("not registered");
                }
            } else {
                // Page not found in config
                g_canvas->setTextColor(ST77XX_RED);
                g_canvas->setCursor(0, 20);
                g_canvas->println("Error: Page not");
                g_canvas->println("configured");
            }
            printf("=== END PAGE %u ===\n\n", current_page);
            last_page = current_page;
            refresh_now = false;

            // Copy canvas to simulator only when content changes
            uint16_t *canvas_buf = g_canvas->getBuffer();
            uint16_t *sim_buf = sim.getBuffer();
            for (uint32_t i = 0; i < display_width * display_height; i++) {
                sim_buf[i] = canvas_buf[i];
            }
        }

        // Render
        sim.present();

        // 60 FPS
        SDL_Delay(16);
    }

    exit_loop:
    std::cout << "Emulator shutting down..." << std::endl;
    delete g_canvas;
    return 0;
}
