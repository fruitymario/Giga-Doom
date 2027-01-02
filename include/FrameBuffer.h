#pragma once
#include <stdint.h>

constexpr int FB_WIDTH = 768;
constexpr int FB_HEIGHT = 480;

bool frameBufferInit();
uint16_t* frameBufferPixels();
void frameBufferPresent();
void clearBuffer();
uint32_t getFrameCount();

inline uint32_t getPixelIndex(uint32_t x, uint32_t y) {
    return x + y * FB_WIDTH;
}

static inline uint16_t convertToRgb565(uint8_t r, uint8_t g, uint8_t b) {
    return ((r & 0b11111000) << 8) | ((g & 0b11111100) << 3) | (b >> 3);
}