#ifndef ARDUINO_H
#define ARDUINO_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void abort_arduino(char *reason);
char char_from_arduino_input(uint32_t code);

extern const uint32_t EqualSign;
extern const uint32_t Clear;

#ifdef __cplusplus
}
#endif

#endif
