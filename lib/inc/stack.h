#ifndef STACK_H
#define STACK_H

#include <linux/list.h>
#include <linux/atomic.h>

typedef struct {
    struct list_head list;
    int data; 
} hw_stack_entry_t;

typedef struct {
    struct list_head elements;
    atomic_t size;
} hw_stack_t;

#endif // STACK_H