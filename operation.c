#include "operation.h"
#include "arduino.h"

#include <math.h>
#include <stdlib.h>

// There is only 4 types of operations supported: +, -, *, /
// OPERATION_NUMBER means to look for a number in Operation->number
typedef enum OperationKind {
    OPERATION_NUMBER = 0,
    OPERATION_ADD,
    OPERATION_SUBTRACT,
    OPERATION_MULTIPLY,
    OPERATION_DIVIDE
} OperationKind;

// Operation to be evaluated, it has the shape of tree, so:
// 1 + 2 would be represented as:
// 
//      + (kind = OPERATION_ADD, number = 0)
//     / \
//    /  8 (kind = OPERATION_NUMBER, number = 8)
//   45 (kind = OPERATION_NUMBER, number = 45)     
//
struct Operation {
    OperationKind kind;
    double number;
    struct Operation *left;
    struct Operation *right;
};

// represent a simple number, input is something like "123"
Operation *new_number_operation(double number) {
    Operation *operation = malloc(sizeof(*operation));
    if (operation == NULL) {
        abort_arduino("Dynamic allocation failed");
    }

    operation->kind = OPERATION_NUMBER;
    operation->number = number;
    operation->left = NULL;
    operation->right = NULL;
    return operation;
}

// represent a operation between two other operations, input is something like "1 + 2"
Operation *new_binary_operation(char symbol, Operation *left, Operation *right) {
    Operation *operation = malloc(sizeof(*operation));
    if (operation == NULL) {
        abort_arduino("Dynamic allocation failed");
    }

    switch (symbol) {
    case '+':
        operation->kind = OPERATION_ADD;
        break;
    case '-':
        operation->kind = OPERATION_SUBTRACT;
        break;
    case '*':
        operation->kind = OPERATION_MULTIPLY;
        break;
    case '/':
        operation->kind = OPERATION_DIVIDE;
        break;
    default:
        free(operation);
        abort_arduino("Unknown operator");
    }

    operation->number = 0;
    operation->left = left;
    operation->right = right;
    return operation;
}

// recursively evaluate the operation
double evaluate_operation(const Operation *operation) {
    if (operation == NULL) {
        return NAN;
    }

    switch (operation->kind) {
    case OPERATION_NUMBER: // if the operation is a number, return the number
        return operation->number;
    case OPERATION_ADD: // if the operation is an addition, evaluate the left and right operations and return the sum
        return evaluate_operation(operation->left) + evaluate_operation(operation->right);
    case OPERATION_SUBTRACT: // etc...
        return evaluate_operation(operation->left) - evaluate_operation(operation->right);
    case OPERATION_MULTIPLY:
        return evaluate_operation(operation->left) * evaluate_operation(operation->right);
    case OPERATION_DIVIDE: {
        double left = evaluate_operation(operation->left);
        double right = evaluate_operation(operation->right);
        // make sure I don't divide by zero
        if (right == 0.0) {
            return NAN;
        }
        return left / right;
    }
    }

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

// operation->kind
char operation_symbol(const Operation *operation) {
    switch (operation->kind) {
    case OPERATION_ADD:
        return '+';
    case OPERATION_SUBTRACT:
        return '-';
    case OPERATION_MULTIPLY:
        return '*';
    case OPERATION_DIVIDE:
        return '/';
    case OPERATION_NUMBER:
        return '\0';
    }

    return '\0';
}

// operation->number
double operation_number(const Operation *operation) {
    return operation->number;
}

// operation->left
const Operation *operation_left(const Operation *operation) {
    return operation->left;
}

// operation->right
const Operation *operation_right(const Operation *operation) {
    return operation->right;
}
