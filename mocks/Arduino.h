#pragma once

#include <cstdint>
#include <cstddef>
#include <string>

// Minimal Arduino stub for desktop emulator
using String = std::string;

inline uint32_t millis() { return 0; }
inline void delay(uint32_t ms) {}
inline void delayMicroseconds(uint32_t us) {}

// Other common Arduino functions/types you might need
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2

inline void pinMode(uint8_t pin, uint8_t mode) {}
inline void digitalWrite(uint8_t pin, uint8_t val) {}
inline int digitalRead(uint8_t pin) { return 0; }
inline int analogRead(uint8_t pin) { return 0; }
inline void analogWrite(uint8_t pin, int val) {}

// Serial stub
class Serial_t {
public:
    void begin(unsigned long baud) {}
    void println(const char* msg) {}
    void println(int value) {}
    void println(float value) {}
    void print(const char* msg) {}
    void print(int value) {}
    void print(float value) {}
};

extern Serial_t Serial;