#include <Arduino_H7_Video.h>
#include <ArduinoGraphics.h>
#include <SDRAM.h>
#include "Fatal.h"

Arduino_H7_Video Display(800, 480, GigaDisplayShield);
static uint16_t* frame = nullptr;
static Image* frameImg = nullptr;

static uint32_t frameCount = 0;

static inline uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b){
  return ((r & 0b11111000) << 8) | ((g & 0b11111100) << 3) | (b >> 3);
}

void setup(){
  Serial.begin(115200);
  delay(1000);
  // Display.begin();
  // frame = (uint16_t*)SDRAM.malloc(640 * 400 * sizeof(uint16_t));
  // if(!frame){
  //   Serial.println("SDRAM alloc failed");
  //   while(true){}
  // }
  // frameImg = new Image(ENCODING_RGB16, (uint8_t*)frame, 640, 400);
  fatal("test");
  
}

void loop(){
}
