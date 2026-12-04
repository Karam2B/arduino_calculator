#ifndef ARDUINO_H
#define ARDUINO_H

extern const unsigned long One;
extern const unsigned long Two;
extern const unsigned long Three;
extern const unsigned long Four;
extern const unsigned long Five;
extern const unsigned long Six;
extern const unsigned long Seven;
extern const unsigned long Eight;
extern const unsigned long Nine;
extern const unsigned long Zero;
extern const unsigned long Dot;
extern const unsigned long EqualSign;
extern const unsigned long Clear;
extern const unsigned long Plus;
extern const unsigned long Minus;
extern const unsigned long Divide;
extern const unsigned long Multiply;
extern const unsigned long OpenParenthesis;
extern const unsigned long CloseParenthesis;

void abort_arduino(const char *reason);
char char_from_arduino_input(unsigned long code);

#endif
