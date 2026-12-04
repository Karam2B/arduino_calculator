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


    printf("All tests passed\n");

    return 0;
}

#endif


