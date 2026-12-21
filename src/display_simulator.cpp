#include "display_simulator.h"
#include <cstring>
#include <iostream>

DisplaySimulator::DisplaySimulator(uint16_t width, uint16_t height)
    : width(width), height(height), window(nullptr), renderer(nullptr), 
      texture(nullptr), running(true) {
    framebuffer = new uint16_t[width * height];
    clear(0x0000);  // Black
}

DisplaySimulator::~DisplaySimulator() {
    if (texture) SDL_DestroyTexture(texture);
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    if (framebuffer) delete[] framebuffer;
    SDL_Quit();
}

bool DisplaySimulator::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
        return false;
    }

    window = SDL_CreateWindow(
        "ESP32 Display Emulator",
        (int)width,
        (int)height,
        0
    );

    if (!window) {
        std::cerr << "Failed to create window: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return false;
    }

    renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) {
        std::cerr << "Failed to create renderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return false;
    }

    texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        width,
        height
    );

    if (!texture) {
        std::cerr << "Failed to create texture: " << SDL_GetError() << std::endl;
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return false;
    }

    std::cout << "Display simulator initialized: " << width << "x" << height << std::endl;
    std::cout << "Keys: D=Page Swap, O=Orientation, Q=Quit" << std::endl;

    return true;
}

void DisplaySimulator::drawPixel(int16_t x, int16_t y, uint16_t color) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        framebuffer[y * width + x] = color;
    }
}

void DisplaySimulator::clear(uint16_t color) {
    for (int i = 0; i < width * height; i++) {
        framebuffer[i] = color;
    }
}

void DisplaySimulator::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
    for (int yy = y; yy < y + h && yy < height; yy++) {
        for (int xx = x; xx < x + w && xx < width; xx++) {
            if (yy >= 0 && xx >= 0) {
                framebuffer[yy * width + xx] = color;
            }
        }
    }
}

void DisplaySimulator::drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
    // Top
    for (int xx = x; xx < x + w && xx < width; xx++) {
        if (y >= 0 && y < height) framebuffer[y * width + xx] = color;
    }
    // Bottom
    for (int xx = x; xx < x + w && xx < width; xx++) {
        if (y + h - 1 >= 0 && y + h - 1 < height) 
            framebuffer[(y + h - 1) * width + xx] = color;
    }
    // Left
    for (int yy = y; yy < y + h && yy < height; yy++) {
        if (x >= 0) framebuffer[yy * width + x] = color;
    }
    // Right
    for (int yy = y; yy < y + h && yy < height; yy++) {
        if (x + w - 1 >= 0 && x + w - 1 < width) 
            framebuffer[yy * width + x + w - 1] = color;
    }
}

// Convert RGB565 (5-6-5 bits) to ARGB8888 (8-8-8 bits per channel)
static inline uint32_t rgb565_to_argb8888(uint16_t rgb565) {
    // Extract 5-bit R, 6-bit G, 5-bit B components
    uint8_t r5 = (rgb565 >> 11) & 0x1F;
    uint8_t g6 = (rgb565 >> 5) & 0x3F;
    uint8_t b5 = rgb565 & 0x1F;

    // Scale to 8-bit: shift left and replicate MSBs to LSBs for better precision
    uint8_t r8 = (r5 << 3) | (r5 >> 2);
    uint8_t g8 = (g6 << 2) | (g6 >> 4);
    uint8_t b8 = (b5 << 3) | (b5 >> 2);

    // Pack as ARGB8888: alpha=0xFF, then RGB
    return 0xFF000000 | (r8 << 16) | (g8 << 8) | b8;
}

void DisplaySimulator::present() {
    void *pixels;
    int pitch;
    SDL_LockTexture(texture, nullptr, &pixels, &pitch);

    // Debug: Log pitch value on first frame
    static bool logged = false;
    if (!logged) {
        std::cout << "SDL3 Texture pitch: " << pitch << " bytes per row" << std::endl;
        std::cout << "Expected pitch: " << (width * 4) << " bytes per row (width * 4 for ARGB8888)" << std::endl;
        logged = true;
    }

    uint16_t *src16 = (uint16_t *)framebuffer;
    uint8_t  *dst   = (uint8_t *)pixels;

    for (int y = 0; y < height; ++y) {
        uint32_t *dst32 = (uint32_t *)(dst + y * pitch);
        for (int x = 0; x < width; ++x) {
            dst32[x] = rgb565_to_argb8888(src16[y * width + x]);
        }
    }

    // Debug: Compare framebuffer vs texture pixel-by-pixel
    static int debug_run = 0;
    if (debug_run == 0) {
        int y0 = 30, y1 = 40;
        std::cout << "\n=== Pixel-by-pixel comparison (text region) ===" << std::endl;
        for (int y = y0; y < y1 && y < height; ++y) {
            uint32_t *dst32 = (uint32_t *)(dst + y * pitch);
            std::cout << "y=" << y << ": ";
            for (int x = 0; x < 40 && x < width; ++x) {
                uint16_t s = src16[y * width + x];
                uint32_t d = dst32[x];

                int sb = (s == 0x0000) ? 0 : 1;              // framebuffer on/off
                int db = ((d & 0x00FFFFFFu) == 0) ? 0 : 1;   // texture on/off (ignore alpha)

                std::cout << (sb ^ db);  // 0 = match, 1 = mismatch
            }
            std::cout << std::endl;
        }
        debug_run++;
    }

    SDL_UnlockTexture(texture);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_FRect dst_rect = {0, 0, (float)width, (float)height};
    SDL_RenderTexture(renderer, texture, nullptr, &dst_rect);
    SDL_RenderPresent(renderer);
}

bool DisplaySimulator::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                running = false;
                return false;
            case SDL_EVENT_KEY_DOWN:
                switch (event.key.key) {
                    case SDLK_Q:
                        running = false;
                        return false;
                    // Button events handled in main - just return true
                    default:
                        break;
                }
                break;
            default:
                break;
        }
    }
    return true;
}
