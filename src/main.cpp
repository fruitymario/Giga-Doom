#include <Arduino_H7_Video.h>
#include <ArduinoGraphics.h>

Arduino_H7_Video Display(800, 480, GigaDisplayShield);


void setup(){
    Display.begin();
    Display.beginDraw();
    Display.background(0,0,0);
    Display.clear();
    Display.fill(255,0,0);
    Display.rect(100,100,200,120);
    Display.endDraw();
    
}

void loop(){
}
