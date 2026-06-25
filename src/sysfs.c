#include <linux/moduleparam.h>
#include "lib/inc/stack.h"
#include "lib/inc/stack_ops.h"

extern hw_stack_t *p_g_stack;

static int push = 0;

static int push_set(const char *val, const struct kernel_param *kp) {
    auto ret = kstrtoint(val, 10, &push);
    if (ret == ERANGE || ret == EINVAL) {
        pr_err("Error set push_value value\n");
    }

    if(p_g_stack == NULL) {
        return -1;
    }

    stack_push(p_g_stack, push);

    return ret;
}


static const struct kernel_param_ops push_params = {
    .set = push_set,
};
module_param_cb(push, &push_params, &push, S_IWUSR|S_IWGRP);
MODULE_PARM_DESC(push_value, "push value into the stack");

static int size = 0;
static int size_get(char *val, const struct kernel_param *kp) {
    return sprintf(val, "%d\n", stack_size(p_g_stack));
}
static const struct kernel_param_ops size_params = {
    .get = size_get,
};

module_param_cb(size, &size_params, &size, S_IRUGO);
MODULE_PARM_DESC(size, "return stack size");

static int peek = 0;
static int peek_get(char *val, const struct kernel_param *kp) {
    return sprintf(val, "%d\n", stack_peek(p_g_stack));
}
static const struct kernel_param_ops peek_params = {
    .get = peek_get,
};

module_param_cb(peek, &peek_params, &peek, S_IRUGO);
MODULE_PARM_DESC(peek, "return peek value");

static int pop = 0;
static int pop_get(char *val, const struct kernel_param *kp) {
    return sprintf(val, "%d\n", stack_pop(p_g_stack));
}
static const struct kernel_param_ops pop_params = {
    .get = pop_get,
};

module_param_cb(pop, &pop_params, &pop, S_IRUGO);
MODULE_PARM_DESC(pop, "return pop value");

static int is_empty = 0;
static int is_empty_get(char *val, const struct kernel_param *kp) {
    return sprintf(val, "%d\n", stack_is_empty(p_g_stack));
}
static const struct kernel_param_ops is_empty_params = {
    .get = is_empty_get,
};

module_param_cb(is_empty, &is_empty_params, &is_empty, S_IRUGO);
MODULE_PARM_DESC(is_empty, "return is_empty value");

static int clear = 0;
static int clear_set(const char *val, const struct kernel_param *kp) {
    auto ret = kstrtoint(val, 10, &clear);
    if (ret == ERANGE || ret == EINVAL) {
        pr_err("Error set clear value\n");
    }

    if(clear == 1) {
        stack_clear(p_g_stack);
    }

    return ret;
}
static const struct kernel_param_ops clear_params = {
    .set = clear_set,
};

module_param_cb(clear, &clear_params, &clear, S_IWUSR|S_IWGRP);
MODULE_PARM_DESC(clear, "clear the stack");