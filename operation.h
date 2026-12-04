#ifndef OPERATION_H
#define OPERATION_H

typedef struct Operation Operation;

#ifdef __cplusplus
extern "C" {
#endif

Operation *new_number_operation(double number);
Operation *new_binary_operation(char symbol, Operation *left, Operation *right);
double evaluate_operation(const Operation *operation);
void free_operation(Operation *operation);

#ifdef __cplusplus
}
#endif

#endif
