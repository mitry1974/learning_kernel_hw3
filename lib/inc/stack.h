#ifndef STACK_H
#define STACK_H

#include <linux/list.h>

struct stack_entry {
    struct list_head list;
    int data; 
};

struct stack {
    struct list_head elements;
    int size;
};

#endif // STACK_H