#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C"{
#endif

void fatal(const char* e) __attribute__((noreturn));
//since the status LEDs can only be on or off apparently
void setLEDColor(bool r, bool g, bool b);

#ifdef __cplusplus
}
#endif