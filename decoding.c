#include "decoding.h"
#include "arduino.h"
#include <stdlib.h>


Operation *parse_value(char **input) {
    int number = 0;
    while (**input >= '0' && **input <= '9') {
        number = number * 10 + (**input - '0');
        (*input)++;
    }
    return new_number_operation(number);
}

Operation *parse_operation(char **input) {
    Operation *left;

    // 1. skip '('
    // 2. parse what is inside the parentheses
    // 3. skip ')'
    if (**input == '(') {
        (*input)++; 
        left = parse_operation(input);
        (*input)++; 
    } else {
        left = parse_value(input);
    }

    // if there is no more input, return the parsed operation
    if (**input == '\0' || **input == ')') {
        return left;
    }

    // if there is more input:
    //    1. parse next character as symbol (+, -, *, /)
    //    2. parse the right operand
    char symbol = **input;
    (*input)++;
    Operation *right = parse_operation(input);
    return new_binary_operation(symbol, left, right);
}

// Parse a string to an operation
// (char*) is a reference to the tip of the string
// (char**) is allowing us to modify that tip itself (advancing the pointer)
// 
// in rust char* is String
// and char** is &mut String
Operation *string_to_operation(char *input) {
    return parse_operation(&input);
}

