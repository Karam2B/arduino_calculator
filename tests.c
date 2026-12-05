#ifndef ARDUINO

#include "decoding.h"
#include "operation.h"
#include "string.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int expect_value(char *input, double expected) {
    Operation *operation = string_to_operation(input);
    double actual = evaluate_operation(operation);
    if (actual == expected) {
        free_operation(operation);
        printf("success:   %s = %f\n", input, actual);
    } else {
        free_operation(operation);
        printf("failed:    %s = %.1f != %.1f\n", input, actual, expected);
        exit(0);
        return 0;
    }
}


int expect_screen(char *input, char *expected) {
    char displayed[17];
    char first = before_last_fifteen(input);
    char *rest = last_fifteen(input);

    if (first == '\0') {
        displayed[0] = '\0';
    } else {
        displayed[0] = first;
        displayed[1] = '\0';
    }
    strcat(displayed, rest);

    if (strlen(rest) > 15 || strlen(displayed) > 16 || strcmp(displayed, expected) != 0) {
        printf("failed:    screen \"%s\" -> \"%s\" != \"%s\"\n", input, displayed, expected);
        exit(0);
        return 0;
    }

    printf("success:   screen \"%s\" -> \"%s\"\n", input, displayed);
    return 1;
}

int main() {
    expect_value("1+2", 3);
    expect_value("8-3", 5);
    expect_value("6*7", 42);
    expect_value("8/2", 4);
    expect_value("2+3*4", 14);
    expect_value("(2+3)*4", 20);
    expect_value("2*(3+4)", 14);
    expect_value("(1+2)*(3+4)", 21);
    expect_value("((2+3)*4)-5", 15);
    expect_value("2*(3+(4*5))", 46);

    expect_screen("", "");
    expect_screen("1", "1");
    expect_screen("1+2", "1+2");
    expect_screen("123456789012345", "123456789012345");
    expect_screen("1234567890123456", "1234567890123456");
    expect_screen("12345678901234567", ".345678901234567");
    expect_screen("12345678901234567890", ".678901234567890");

    printf("All tests passed\n");

    return 0;
}

#endif


