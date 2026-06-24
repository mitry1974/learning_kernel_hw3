#ifndef STACK_OPS_H
#define STACK_OPS_H

#include "stack_result.h"

void stack_init(hw_stack_t* pstack);
int stack_push(hw_stack_t* pstack, int value);
int stack_pop(hw_stack_t* pstack);
int stack_peek(hw_stack_t* pstack);
int stack_is_empty(hw_stack_t* pstack);
int stack_size(hw_stack_t* pstack);
void stack_clear(hw_stack_t* pstack);

#endif // STACK_OPS_H