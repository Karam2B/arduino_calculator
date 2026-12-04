#ifndef DECODING_H
#define DECODING_H

#include "operation.h"
#include "string.h"

#ifdef __cplusplus
extern "C" {
#endif

Operation *string_to_operation(char *input);

#ifdef __cplusplus
}
#endif

#endif
