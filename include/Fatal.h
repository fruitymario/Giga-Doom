#pragma once

#ifdef __cplusplus
extern "C"{
#endif

void fatal(const char* e) __attribute__((noreturn));
//since the status LEDs can only be on or off apparently
void setLEDColor(bool _r, bool _g, bool _b);
void setBlinking(bool _blinking);

#ifdef __cplusplus
}
#endif