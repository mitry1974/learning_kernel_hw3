#include <linux/list.h>
#include <linux/slab.h>
#include "./inc/stack.h"
#include "./inc/stack_ops.h"

void stack_init(stack* pstack) {
}

int stack_push(stack* pstack, int value) {
    stack_entry* entry = kmalloc(sizeof(stack_entry), GPF_KERNEL);
    entry->data = value;
    entry->
    list_add();
}

int stack_pop(stack* pstack) {

}

int stack_peek(stack* pstack) {

}

int stack_is_empty(stack* pstack) {

}

int stack_size(stack* pstack) {

}

void stack_clear(stack* pstack) {

}