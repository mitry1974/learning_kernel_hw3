#ifndef STACK_OPS_H
#define STACK_OPS_H

void stack_init(stack* pstack);
int stack_push(stack* pstack, int value);
int stack_pop(stack* pstack);
int stack_peek(stack* pstack);
int stack_is_empty(stack* pstack);
int stack_size(stack* pstack);
void stack_clear(stack* pstack);

#endif // STACK_OPS_H