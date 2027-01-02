#include "Fatal.h"
#include "FrameBuffer.h"
#include "TestPattern.h"
#include <Arduino.h>
#include <stdint.h>

// static uint32_t testPatternFillTime = 0;
// static uint32_t frameBufferPresentTime = 0;

void setup(){
  Serial.begin(115200);
  if(!frameBufferInit()) {
    fatal("FrameBuffer init failed");
  }
}

void loop(){
  //int currentTime = micros();
  testPatternFill();
  //testPatternFillTime += micros() - currentTime;
  //currentTime = micros();
  frameBufferPresent();
  //frameBufferPresentTime += micros() - currentTime;
  
  // if(getFrameCount() % 30 == 29){
  //   Serial.println(testPatternFillTime / 30);
  //   Serial.println(frameBufferPresentTime / 30);

  //   testPatternFillTime = 0;
  //   frameBufferPresentTime = 0;
  // }
}
