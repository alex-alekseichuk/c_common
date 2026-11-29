#pragma once
/**
 * Stack interface for a stack of type T.
 */

#include "common/common.h"

_BEGIN_EXTERN_C

#define DECL_STACK_T_NAME(T, StackName) \
typedef struct StackName StackName; \
typedef struct StackName##VTable { \
    int (*push)(StackName *s, T value); \
    T   (*pop)(StackName *s); \
    T   (*top)(StackName *s); \
    int (*empty)(StackName *s); \
} StackName##VTable; \
typedef struct StackName { \
    StackName##VTable *vTable; \
} StackName; \

#define DECL_STACK_T(T) DECL_STACK_T_NAME(T, T##Stack)

#define STACK_PUSH(stack, value) ((stack)->vTable->push((stack), (value)))
#define STACK_POP(stack) ((stack)->vTable->pop((stack)))
#define STACK_TOP(stack) ((stack)->vTable->top((stack)))
#define STACK_EMPTY(stack) ((stack)->vTable->empty((stack)))

_END_EXTERN_C
