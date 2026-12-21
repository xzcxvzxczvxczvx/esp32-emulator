#ifndef DISPLAY_SIMULATOR_H
#define DISPLAY_SIMULATOR_H

#include <cstdint>
#include <SDL3/SDL.h>

class DisplaySimulator {
public:
    DisplaySimulator(uint16_t width, uint16_t height);
    ~DisplaySimulator();

    // Initialize SDL and window
    bool init();

    // Framebuffer operations
    void drawPixel(int16_t x, int16_t y, uint16_t color);
    void clear(uint16_t color);
    void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);

    // Render to screen
    void present();

    // Input handling
    bool handleEvents();
    bool isRunning() const { return running; }

    // Getters
    uint16_t getWidth() const { return width; }
    uint16_t getHeight() const { return height; }
    uint16_t *getBuffer() { return framebuffer; }

private:
    uint16_t width, height;
    uint16_t *framebuffer;
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    bool running;
    const int SCALE = 3;  // 3x zoom for visibility
};

#endif // DISPLAY_SIMULATOR_H
