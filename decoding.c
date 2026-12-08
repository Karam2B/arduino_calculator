#include "decoding.h"
#include "arduino.h"
#include <stdio.h>

/*
    Note: I used `char**` type because I'm interested in
        1. `char*` acts like a cursor I can read from `**input`
        2. `char**` provides a way to advance that cursor `(*input)++`
*/

/// Parse a string if the first character is a number
Operation *parse_number(char **input) {
    int number = 0;
    while (**input >= '0' && **input <= '9') {
        // numbers like `3` have an ASCII value of '51` 
        // I need to subsract `0` which is `48` to get the number 3
        number = number * 10 + (**input - '0');
        (*input)++;
    }
    return new_number_operation(number);
}

/// Parse a string to operation
Operation *parse_operation(char **input) {
    Operation *first;

    if (**input == '(') {
        // if the first character is a '(':
        //      1. skip '('
        //      2. parse what is inside the parentheses
        //      3. skip ')'
        (*input)++; 
        first = parse_operation(input);
        (*input)++; 
    } else if (**input >= '0' && **input <= '9') {
        // if the first character is a number, parse it as a number
        first = parse_number(input);
    } else {
        // Strings have invalid format, abort the program and ask the user to reset the Arduino
        char buffer[100];
        snprintf(buffer, sizeof(buffer), "Invalid input: %s", *input);
        abort_arduino(buffer);
        return NULL;
    }

    // if there is no more input, return the parsed operation
    if (**input == '\0' || **input == ')') {
        return first;
    }

    // if there is more input:
    //    1. parse next character as symbol (+, -, *, /)
    //    2. parse the right side of the operation
    char symbol = **input;
    (*input)++;
    Operation *right = parse_operation(input);
    return new_binary_operation(symbol, first, right);
}

/// Parse a string to an operation.
Operation *string_to_operation(char *input) {
    Operation *operation = parse_operation(&input);
    if (operation == NULL) {
        return NULL;
    }

    // `parse_operation` should advance the pointer to the end of the input
    if (*input != '\0') {
        char buffer[100];
        snprintf(buffer, sizeof(buffer), "unfinished input: %s", input);
        abort_arduino(buffer);
        free_operation(operation);
        return NULL;
    }

    return operation;
}

