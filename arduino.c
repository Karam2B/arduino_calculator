#include "arduino.h"
#include <stdint.h>

/// `abort_arduino` and `debug_arduino` have different implementations
/// depending on whether they run on `arduino_calculator.ino` or `tests.c`
/// here is the implementation for `tests.c`
#ifndef ARDUINO

    #include <stdio.h>
    #include <stdlib.h>

    void abort_arduino(char *reason) {
        printf("%s\n", reason);
        exit(1);
    }

    void debug_arduino(char *message) {
        printf("%s\n", message);
    }

#endif


/// Codes that the IR remote sends to the Arduino when a button is pressed
const uint32_t One = 0xFF30CF;
const uint32_t Two = 0xFF18E7;
const uint32_t Three = 0xFF7A85;
const uint32_t Four = 0xFF10EF;
const uint32_t Five = 0xFF38C7;
const uint32_t Six = 0xFF5AA5;
const uint32_t Seven = 0xFF42BD;
const uint32_t Eight = 0xFF4AB5;
const uint32_t Nine = 0xFF52AD;
const uint32_t Zero = 0xFF6897;
const uint32_t EqualSign = 0xFFE01F;
const uint32_t Clear = 0xFF22DD;
const uint32_t Plus = 0xFF9867;
const uint32_t Minus = 0xFFB04F;
const uint32_t Divide = 0xFFA857;
const uint32_t Multiply = 0xFF906F;
const uint32_t OpenParenthesis = 0xFF02FD;
const uint32_t CloseParenthesis = 0xFFC23D;

/// Converts the code sent by the IR remote to a character
char char_from_arduino_input(uint32_t code) {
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
