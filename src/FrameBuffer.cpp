#include "FrameBuffer.h"
#include <Arduino_H7_Video.h>
#include <dsi.h>
#include <ArduinoGraphics.h>
#include <SDRAM.h>

static constexpr uint32_t screenHeight = 480;
static constexpr uint32_t screenWidth = 800;
static constexpr uint32_t TILE = 16;

static Arduino_H7_Video Display(screenWidth, screenHeight, GigaDisplayShield);
static uint16_t* frame = nullptr;
static Image* frameImage = nullptr;
static constexpr uint32_t OFFSET_X = (screenWidth - FB_WIDTH) / 2;
static constexpr uint32_t OFFSET_Y = (screenHeight - FB_HEIGHT) / 2;

static uint32_t frameCount = 0;

bool frameBufferInit(){
    Display.begin();
    frame = (uint16_t*)SDRAM.malloc(FB_WIDTH * FB_HEIGHT * sizeof(uint16_t));

    if(!frame) {
        return false;
    }

    frameImage = new Image(ENCODING_RGB16, (uint8_t*)frame, FB_WIDTH, FB_HEIGHT);

    //Called twice to clear both buffers
    clearBuffer();
    clearBuffer();
    return true;
}

uint16_t* frameBufferPixels(){
    return frame;
}

// static constexpr int COPY_METHOD = 2;


static inline void copyPixel(uint16_t* backBuffer, uint32_t displayXSize, uint32_t x, uint32_t y){
    uint32_t screenX = x + OFFSET_X;
    uint32_t screenY = y + OFFSET_Y;
    uint32_t nativeX = (screenHeight - 1) - screenY;
    backBuffer[screenX * displayXSize + nativeX] = frame[getPixelIndex(x, y)];
}

void frameBufferPresent(){
    // static uint32_t copyTotal = 0,
    //     cleanTotal = 0,
    //     swapTotal = 0,
    //     samples = 0;

    uint16_t* backBuffer = (uint16_t*)dsi_getCurrentFrameBuffer();
    uint32_t displayXSize = dsi_getDisplayXSize();

    //uint32_t t0 = micros();

    // if(COPY_METHOD == 0){
    //     for (uint32_t y = 0; y < FB_HEIGHT; y++)
    //         for (uint32_t x = 0; x < FB_WIDTH; x++)
    //             copyPixel(backBuffer, displayXSize, x, y);
    // }

    // else if (COPY_METHOD == 1){
    //     for (uint32_t x = 0; x < FB_WIDTH; x++)
    //         for (uint32_t y = 0; y < FB_HEIGHT; y++)
    //             copyPixel(backBuffer, displayXSize, x, y);
    // }

    //else {
        for (uint32_t ty = 0; ty < FB_HEIGHT; ty += TILE) {
            uint32_t yEnd = (ty + TILE < FB_HEIGHT) ? ty + TILE : FB_HEIGHT;
            for (uint32_t tx = 0; tx < FB_WIDTH; tx += TILE) {
                uint32_t xEnd = (tx + TILE < FB_WIDTH) ? tx + TILE : FB_WIDTH;
                for (uint32_t x = tx; x < xEnd; x++) {
                    for (uint32_t y = ty; y < yEnd; y++){
                        copyPixel(backBuffer, displayXSize, x, y);
                    }
                }
            }
        }
    //}

    //uint32_t t1 = micros();
    SCB_CleanDCache_by_Addr(backBuffer, screenHeight * screenWidth * sizeof(uint16_t));
    //uint32_t t2 = micros();
    dsi_drawCurrentFrameBuffer();
    //uint32_t t3 = micros();
    frameCount++;

    //copyTotal  += t1 - t0;
    //cleanTotal += t2 - t1;
    //swapTotal  += t3 - t2;
    //samples++;

    // if (samples == 30) {
    //     Serial.print("method "); Serial.print(COPY_METHOD);
    //     Serial.print("  copy: ");  Serial.print(copyTotal  / samples / 1000.0); Serial.print(" ms");
    //     Serial.print("  clean: "); Serial.print(cleanTotal / samples / 1000.0); Serial.print(" ms");
    //     Serial.print("  swap: ");  Serial.print(swapTotal  / samples / 1000.0); Serial.println(" ms");
    //     copyTotal = cleanTotal = swapTotal = samples = 0;
    // }

    // for(uint32_t y = 0; y < FB_HEIGHT; y++){
    //     uint32_t screenY = y + OFFSET_Y;
    //     for(uint32_t x = 0; x < FB_WIDTH; x++){
    //         uint32_t screenX = x + OFFSET_X;
    //         uint32_t index = screenX * displayXSize + (screenHeight - 1) - screenY;

    //         backBuffer[index] = frame[getPixelIndex(x, y)];
    //     }
    // }
    // SCB_CleanDCache_by_Addr(backBuffer, screenHeight * screenWidth * sizeof(uint16_t));
    // dsi_drawCurrentFrameBuffer();
    //frameCount++;
}

void clearBuffer(){
    Display.beginDraw();
    Display.background(0x0);
    Display.clear();
    Display.endDraw();
}

uint32_t getFrameCount(){
    return frameCount;
}