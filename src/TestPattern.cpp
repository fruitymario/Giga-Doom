#include "TestPattern.h"
#include "FrameBuffer.h"

void testPatternFill(){
    uint16_t* frame = frameBufferPixels();
    for(uint32_t y = 0; y < FB_HEIGHT; y++){
        for(uint32_t x = 0; x < FB_WIDTH; x++){
            uint8_t r = x + getFrameCount();
            uint8_t g = y + getFrameCount();
            frame[getPixelIndex(x, y)] = convertToRgb565(r, g, 0);
        }
    }
}