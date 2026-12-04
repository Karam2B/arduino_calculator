#include "arduino.h"



#ifdef ARDUINO

    void abort_arduino(const char *reason) {
        Serial.println(reason);
        lcd.print("Error, reset Arduino");
        while (true) {
            delay(1000);
        }
    }

#else

    #include <stdio.h>
    #include <stdlib.h>
    
    void abort_arduino(const char *reason) {
        printf("%s\n", reason);
        exit(1);
    }

#endif

const unsigned long One = 2222;
const unsigned long Two = 34444;
const unsigned long Three = 18888;
const unsigned long Four = 10000;
const unsigned long Five = 43333;
const unsigned long Six = 26666;
const unsigned long Seven = 6333;
const unsigned long Eight = 39999;
const unsigned long Nine = 22222;
const unsigned long Zero = 12222;
const unsigned long EqualSign = 1111;
const unsigned long Clear = 1112;
const unsigned long Plus = 32222;
const unsigned long Minus = 36666;
const unsigned long Divide = 24444;
const unsigned long Multiply = 8444;
const unsigned long OpenParenthesis = 45555;
const unsigned long CloseParenthesis = 4333;

char char_from_arduino_input(unsigned long code) {
    if (code == One) {
        return '1';
    }
    if (code == Two) {
        return '2';
    }
    if (code == Three) {
        return '3';
    }
    if (code == Four) {
        return '4';
    }
    if (code == Five) {
        return '5';
    }
    if (code == Six) {
        return '6';
    }
    if (code == Seven) {
        return '7';
    }
    if (code == Eight) {
        return '8';
    }
    if (code == Nine) {
        return '9';
    }
    if (code == Zero) {
        return '0';
    }
    if (code == Plus) {
        return '+';
    }
    if (code == Minus) {
        return '-';
    }
    if (code == Divide) {
        return '/';
    }
    if (code == Multiply) {
        return '*';
    }
    if (code == OpenParenthesis) {
        return '(';
    }
    if (code == CloseParenthesis) {
        return ')';
    }
    return '\0';
}
