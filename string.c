#include "string.h"
#include "arduino.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct String {
    /// array of characters
    char *data;
    /// the length of the string, until the null terminator
    int length;
    /// space made available by the dynamic allocation
    int capacity;
};

// Create a new string
//
// Note: I tired to make this function simpler by returning only String, 
//       but it caused a lot of problems with Arduino.
String *new_string() {
    String *string = malloc(sizeof(*string));
    
    // check if the allocation failed
    if (string == NULL) {
        abort_arduino("Dynamic allocation failed");
    }

    string->length = 0;
    string->capacity = 100;
    string->data = (char *)malloc(sizeof(char) * 100);
    
    // check if the allocation failed
    if (string->data == NULL) {
        free(string);
        abort_arduino("Dynamic allocation failed");
    }

    // set the first character to the null terminator
    string->data[0] = '\0';
    return string;
}


// Create a new string from a double value
// this is usefull operation results are doubles.
String *new_string_from_double(double value) {
    char buffer[64];
    
    #ifdef ARDUINO
        // arduino display uses different type of double-to-string conversions
        dtostrf(value, 0, 6, buffer);
    #else
        // code that should run in tests.c runs different code
        snprintf(buffer, sizeof(buffer), "%.15g", value);
    #endif
    String *string = new_string();
    set_string(string, buffer);
    return string;
}


// Free the dynamic allocation of the string
void free_string(String *string) {
    free(string->data);
    free(string);
}

// Make new allocation if the needed capacity is greater than the current capacity
void ensure_capacity(String *string, int needed) {
    if (needed <= string->capacity) {
        // no need to reallocate
        return;
    }

    int new_capacity = string->capacity;
    while (new_capacity < needed) {
        new_capacity += 100;
    }

    char *data = realloc(string->data, (size_t)new_capacity);
    if (data == NULL) {
        abort_arduino("Dynamic allocation failed");
    }

    string->data = data;
    string->capacity = new_capacity;
}

// Set the string to a new value
void set_string(String *string, char *text) {
    if (text == NULL) {
        text = "";
    }

    int length = (int)strlen(text);
    ensure_capacity(string, length + 1);

    for (int i = 0; i < length + 1; i++) {
        // copy the string character by character
        string->data[i] = text[i];
    }

    string->length = length;
}

// Clear the content of the string
void clear_string(String *string) {
    string->data[0] = '\0';
    string->length = 0;
}

// Add a character to the end of the string
void append_string(String *string, char character) {
    if (string == NULL) {
        return;
    }
    ensure_capacity(string, string->length + 2);
    string->data[string->length] = character;
    string->length += 1;
    string->data[string->length] = '\0';
}

char *string_data(String *string) {
    return string->data;
}

// The LCD only fits 16 characters.
// This function returns the last 15 characters of the string.
char *last_fifteen(char *string) {
    int length = (int)strlen(string);
    if (length == 0) {
        return string;
    }
    if (length <= 16) {
        return string + 1;
    }
    return string + length - 15;
}

// The LCD only fits 16 characters.
// if the string is longer than 16 characters, this function returns '.' to indicate that the string is truncated.
// otherwise, it returns the first character of the string.
char before_last_fifteen(char *string) {
    int length = (int)strlen(string);
    if (length == 0) {
        return ' ';
    }
    if (length <= 16) {
        return string[0];
    }
    return '.';
}