#include "Fatal.h"
#include <Arduino.h>
#include <stdint.h>

void fatal(const char* e) {
    Serial.println(e);
    setLEDColor(true, false, false);

    while(true){
        delay(1000);
    }
}

void setLEDColor(bool r, bool g, bool b) {
    pinMode(LEDR, OUTPUT);
    pinMode(LEDG, OUTPUT);
    pinMode(LEDB, OUTPUT);

    digitalWrite(LEDR, (r) ? LOW : HIGH);
    digitalWrite(LEDG, (g) ? LOW : HIGH);
    digitalWrite(LEDB, (b) ? LOW : HIGH);
}