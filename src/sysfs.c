#include <linux/moduleparam.h>
#include "lib/inc/stack.h"
#include "lib/inc/stack_ops.h"

extern hw_stack_t *p_g_stack;

static int push = 0;

static int push_value_set(const char *val, const struct kernel_param *kp) {
    auto ret = kstrtoint(val, 10, &push);
    if (ret == ERANGE || ret == EINVAL) {
        pr_err("Error set push_value value\n");
    }
    pr_info("Got push value: %d\n", push);

    if(p_g_stack == NULL) {
        return -1;
    }

    stack_push(p_g_stack, push);

    return ret;
}

static int push_value_get(char *val, const struct kernel_param *kp) {
    pr_info("pushed value: %d\n", push);
    return sprintf(val, "%d\n", push);
}

static const struct kernel_param_ops push_params = {
    .set = push_value_set,
    .get = push_value_get,
};
module_param_cb(push, &push_params, &push, 0644);
MODULE_PARM_DESC(push_value, "push value into the stack");

static int size = 0;
static int size_get(char *val, const struct kernel_param *kp) {
    pr_info("return stack size: %d\n", size);
    return sprintf(val, "%d\n", stack_size(p_g_stack));
}
static const struct kernel_param_ops size_params = {
    .get = size_get,
};

module_param_cb(size, &size_params, &size, 0444);
MODULE_PARM_DESC(size, "return stack size");

static int peek = 0;
static int peek_get(char *val, const struct kernel_param *kp) {
    pr_info("return peek value: %d\n", peek);
    return sprintf(val, "%d\n", stack_peek(p_g_stack));
}
static const struct kernel_param_ops peek_params = {
    .get = peek_get,
};

module_param_cb(peek, &peek_params, &peek, 0444);
MODULE_PARM_DESC(peek, "return peek value");

static int pop = 0;
static int pop_get(char *val, const struct kernel_param *kp) {
    pr_info("return pop value: %d\n", pop);
    return sprintf(val, "%d\n", stack_pop(p_g_stack));
}
static const struct kernel_param_ops pop_params = {
    .get = pop_get,
};

module_param_cb(pop, &pop_params, &pop, 0444);
MODULE_PARM_DESC(pop, "return pop value");

static int is_empty = 0;
static int is_empty_get(char *val, const struct kernel_param *kp) {
    pr_info("return is_empty value: %d\n", is_empty);
    return sprintf(val, "%d\n", stack_is_empty(p_g_stack));
}
static const struct kernel_param_ops is_empty_params = {
    .get = is_empty_get,
};

module_param_cb(popis_empty, &is_empty_params, &is_empty, 0444);
MODULE_PARM_DESC(is_empty, "return is_empty value");

static int clear = 0;
static int clear_set(const char *val, const struct kernel_param *kp) {
    auto ret = kstrtoint(val, 10, &clear);
    if (ret == ERANGE || ret == EINVAL) {
        pr_err("Error set clear value\n");
    }
    pr_info("Got clear: %d\n", clear);

    if(clear == 1) {
        stack_clear(p_g_stack);
    }

    return ret;
}
static const struct kernel_param_ops clear_params = {
    .set = clear_set,
};

module_param_cb(clear, &clear_params, &clear, 0664);
MODULE_PARM_DESC(clear, "clear the stack");