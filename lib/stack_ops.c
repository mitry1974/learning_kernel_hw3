#include <linux/list.h>
#include <linux/slab.h>
#include <linux/gfp.h> 
#include "./inc/stack.h"
#include "./inc/stack_ops.h"
#include "./inc/stack_result.h"

void stack_init(hw_stack_t* pstack) {
    atomic_set(&pstack->size, 0);
    INIT_LIST_HEAD(&pstack->elements);
}

int stack_push(hw_stack_t* pstack, int value) {
    hw_stack_entry_t* entry = kmalloc(sizeof(hw_stack_entry_t), GFP_KERNEL);
    if (entry == NULL) {
        pr_err("memory allocation error");
        return STACK_NOMEM;
    }
    entry->data = value;
    list_add(&entry->list, &pstack->elements);
    atomic_inc(&pstack->size);
    return STACK_OK;
}

int stack_pop(hw_stack_t* pstack) {
    hw_stack_entry_t* pentry = list_first_entry_or_null(
        &pstack->elements,
        hw_stack_entry_t,
        list
    );
    if (pentry == NULL) {
        return STACK_EMPTY;
    } else {
        atomic_dec(&pstack->size);
        int ret_val = pentry->data;
        list_del(&pentry->list);
        kfree(pentry);
        return ret_val;
    }
}

int stack_peek(hw_stack_t* pstack) {
    hw_stack_entry_t* pentry = list_first_entry_or_null(
        &pstack->elements,
        hw_stack_entry_t,
        list
    );
    
    return pentry == NULL ? STACK_EMPTY : pentry->data;
}

int stack_is_empty(hw_stack_t* pstack) {
    return atomic_read(&pstack->size) == 0 ? 1 : 0;
}

int stack_size(hw_stack_t* pstack) {
    return atomic_read(&pstack->size);
}

void stack_clear(hw_stack_t* pstack) {
    hw_stack_entry_t* entry = NULL;
    hw_stack_entry_t* tmp = NULL;
    list_for_each_entry_safe(
        entry,
        tmp,
        &pstack->elements,
        list
    ) {
        list_del(&entry->list);
        kfree(entry);
    }
    atomic_set(&pstack->size, 0);
}