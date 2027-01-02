#include "Fatal.h"
#include <Arduino.h>

static bool r = true;
static bool g = false;
static bool b = false;

static bool blinking = false;

void fatal(const char* e) {
    Serial.println(e);

    pinMode(LEDR, OUTPUT);
    pinMode(LEDG, OUTPUT);
    pinMode(LEDB, OUTPUT);

    digitalWrite(LEDR, (r) ? LOW : HIGH);
    digitalWrite(LEDG, (g) ? LOW : HIGH);
    digitalWrite(LEDB, (b) ? LOW : HIGH);

    while(true){
        delay(1000);
    }
}

void setLEDColor(bool _r, bool _g, bool _b) {
    r = _r;
    g = _g;
    b = _b;
}

void setBlinking(bool _blinking){
    blinking = _blinking;
}