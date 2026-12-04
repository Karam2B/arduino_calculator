#ifndef ARDUINO_H
#define ARDUINO_H

#ifdef __cplusplus
extern "C" {
#endif

void abort_arduino(char *reason);
char char_from_arduino_input(unsigned long code);

extern const unsigned long EqualSign;
extern const unsigned long Clear;

#ifdef __cplusplus
}
#endif

#endif
