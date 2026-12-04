#include "decoding.h"
#include "operation.h"
#include "string.h"

#include <math.h>
#include <stdio.h>

int expect_value(char *input, double expected) {
    Operation *operation = string_to_operation(input);
    double actual = evaluate_operation(operation);
    if (actual == expected) {
        free_operation(operation);
        return 1;
    } else {
        free_operation(operation);
        return 0;
    }
}

int main() {
    if (expect_value("1+2", 3)
        || expect_value("8-3", 5)
        || expect_value("6*7", 42)
        || expect_value("8/2", 4)
        || expect_value("2+3*4", 14)
        || expect_value("(2+3)*4", 20)
        || expect_value("2*(3+4)", 14)
        || expect_value("(1+2)*(3+4)", 21)
        || expect_value("((2+3)*4)-5", 15)
        || expect_value("2*(3+(4*5))", 46)
        || expect_value("1+(2+(3+(4+(5+6))))", 21)
        || expect_value("((8-2)/2)+((3+1)*2)", 11)
        || expect_value("20-5-3", 12)
        || expect_value("100/5/4", 5)
        || expect_value("1.5+2.5", 4)
        || expect_value(".5*4", 2)
        || expect_value("1.+2", 3)
        || expect_value("-3+5", 2)
        || expect_value("-(2+3)*2", -10)
        || expect_value("2*-3", -6)
        || expect_value("-8/2", -4)
        || expect_value("1 + 2 * 3", 7)
    ) {
            printf("test_operations passed\n");
    } else {
        printf("test_operations failed\n");
    }

    return 0;
}


