#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

static int __init kernel_stack_init(void) {
    pr_info("kernel_stack module init\n");
    return 0;
}

static void __exit kernel_stack_exit(void) {
    pr_info("kernel_stack module exit\n");
}

module_init(kernel_stack_init);
module_exit(kernel_stack_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Dmitry T.");
MODULE_DESCRIPTION("kernel stack module");
MODULE_VERSION("0.0.1");