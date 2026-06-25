#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include "lib/inc/stack.h"
#include "lib/inc/stack_ops.h"

hw_stack_t *p_g_stack = NULL;


static int __init kernel_stack_init(void) {
    pr_info("kernel_stack module init\n");

    p_g_stack = kmalloc(sizeof(hw_stack_t), GFP_KERNEL);
    stack_init(p_g_stack);
    return 0;
}

static void __exit kernel_stack_exit(void) {
    pr_info("kernel_stack module exit\n");
static hw_stack_t *p_g_stack = NULL;
    kfree(p_g_stack);
    p_g_stack = NULL;
}

module_init(kernel_stack_init);
module_exit(kernel_stack_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Dmitry T.");
MODULE_DESCRIPTION("kernel stack module");
MODULE_VERSION("0.0.1");