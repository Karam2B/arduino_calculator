#include "operation.h"
#include "arduino.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>


// Operation to be evaluated, it has the shape of tree, so:
// 45 + 8 would be represented as:
// 
//      + (kind = '+', number = 0)
//     / \
//    /   \
//   /    8 (kind = 'n', number = 8)
//  45 (kind = 'n', number = 45)     
//
// There are two types of operations:
// 1. Simple number, look for `new_number_operation`
// 2. Binary operation, look for `new_binary_operation`
struct Operation {
    /// character representing the operation
    /// it can an operation: '+', '-', '*', '/', or a number 'n'
    char kind;
    /// if kind = 'n', then this represets its value
    double number;

    /// if kind != 'n', then this represets the left and right side of a binary operation
    struct Operation *left;
    struct Operation *right;
};

// represent a simple number.
// 
// example the number 123 is represented with this pseudo-code: {
//      kind = 'n', 
//      number = 123, 
//      left = NULL, 
//      right = NULL
// }
Operation *new_number_operation(double number) {
    Operation *operation = malloc(sizeof(*operation));
    if (operation == NULL) {
        abort_arduino("Dynamic allocation failed");
    }

    operation->kind = 'n';
    operation->number = number;
    operation->left = NULL;
    operation->right = NULL;
    return operation;
}

// represent a operation between two other operations.
// 
// example the operation "1 + 2" is represented with this pseudo-code: {
//      kind = '+', 
//      number = 0, 
//      left = Operation { number = 1 }, 
//      right = Operation { number = 2 }
// }
Operation *new_binary_operation(char symbol, Operation *left, Operation *right) {
    Operation *operation = malloc(sizeof(*operation));
    if (operation == NULL) {
        abort_arduino("Dynamic allocation failed");
    }

    if (symbol != '+' && symbol != '-' && symbol != '*' && symbol != '/') {
        char buffer[100];
        snprintf(buffer, sizeof(buffer), "Invalid operator: %c", symbol);
        free_operation(left);
        free_operation(right);
        free(operation);
        abort_arduino(buffer);
        return NULL;
    }

    operation->kind = symbol;
    operation->number = 0;
    operation->left = left;
    operation->right = right;
    return operation;
}

// recursively evaluate the operation
double evaluate_operation(Operation *operation) {
    if (operation == NULL) {
        return NAN;
    }

    // if the operation is a number, return the number
    if (operation->kind == 'n') {
        return operation->number;
    }

    // otherwise, operation is a binary operation (+, -, *, /) we need to evaluate the left and right operations
    double left_evaluated = evaluate_operation(operation->left);
    double right_evaluated = evaluate_operation(operation->right);

    switch (operation->kind) {

        // if the operation is an addition: left + right
        case '+':
            return left_evaluated + right_evaluated;

        // if the operation is a subtraction: left - right
        case '-':
            return left_evaluated - right_evaluated;

        // if the operation is a multiplication: left * right
        case '*':
            return left_evaluated * right_evaluated;

        // if the operation is a division: left / right
        case '/': {
            if (right_evaluated == 0.0) {
                return NAN;
            }
            return left_evaluated / right_evaluated;
        }
    }
    
    // default case, should never happen if the operation is correctly constructed
    return NAN;
}

// recursively free the operation, so I don't end up with a memory leak
void free_operation(Operation *operation) {
    if (operation == NULL) {
        return;
    }

    free_operation(operation->left);
    free_operation(operation->right);
    free(operation);
}

