#include "string.h"
#include "arduino.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct String {
    char *data;
    int length;
    int capacity;
};

// Create a new string
//
// Note: I tired to make this function simpler by returning only String, 
//       but it caused a lot of problems with Arduino.
String *new_string(void) {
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
    snprintf(buffer, sizeof(buffer), "%.15g", value);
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
    if (string->data != NULL && needed <= string->capacity) {
        return;
    }

    int capacity = string->capacity;
    while (capacity < needed) {
        capacity += 100;
    }

    char *data = realloc(string->data, (size_t)capacity);
    if (data == NULL) {
        abort_arduino("Dynamic allocation failed");
    }

    string->data = data;
    string->capacity = capacity;
}

// Set the string to a new value
void set_string(String *string, char *text) {
    if (text == NULL) {
        text = "";
    }

    int length = (int)strlen(text);
    ensure_capacity(string, length + 1);

    // memcpy is the standard library way to copy a string to another string
    memcpy(string->data, text, (size_t)length + 1);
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

// The other 15 columns. With before_last_fifteen, a string of at most 16
// characters is shown in full. A longer string shows "." and its last 15.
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

// The first LCD column. Longer text uses "." so the row still fits.
char before_last_fifteen(char *string) {
    int length = (int)strlen(string);
    if (length == 0) {
        return '\0';
    }
    if (length <= 16) {
        return string[0];
    }
    return '.';
}