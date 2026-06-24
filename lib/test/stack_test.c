#include <linux/module.h>
#include <kunit/test.h>
#include "stack_test.h"
#include "lib/inc/stack.h"
#include "lib/inc/stack_ops.h"
#include "lib/inc/stack_result.h"

static int stack_suite_init(struct kunit_suite *suite) {

    kunit_info(suite, "stack suite: init\n");
	return 0;
}

static void stack_suite_exit(struct kunit_suite *suite) {
    kunit_info(suite, "stack suite: exit\n");
}

typedef struct {
    hw_stack_t stack_;
} stack_test_ctx_t;

static int stack_test_init(struct kunit *test) {
    stack_test_ctx_t* ctx = kunit_kzalloc(test, sizeof(*ctx), GFP_KERNEL);
    KUNIT_ASSERT_NOT_ERR_OR_NULL(test, ctx);

    stack_init(&ctx->stack_);
    stack_push(&ctx->stack_, 1);
    stack_push(&ctx->stack_, 2);
    stack_push(&ctx->stack_, 3);

    test->priv = ctx;
	return 0;
}

static void stack_test_push(struct kunit *test) {
    hw_stack_t* stack = (hw_stack_t*)(test->priv);
    stack_push(stack, 4);
    KUNIT_EXPECT_EQ(test, stack_size(stack), 4);
    KUNIT_EXPECT_EQ(test, stack_peek(stack), 4);
}

static void stack_test_pop(struct kunit *test) {
    hw_stack_t* stack = (hw_stack_t*)(test->priv);

    KUNIT_EXPECT_EQ(test, stack_pop(stack), 3);
    KUNIT_EXPECT_EQ(test, stack_size(stack), 2);
}

static void stack_test_pop_empty_stack(struct kunit *test) {
    hw_stack_t* stack = (hw_stack_t*)(test->priv);

    stack_pop(stack);
    stack_pop(stack);
    stack_pop(stack);

    KUNIT_EXPECT_EQ(test, stack_pop(stack), STACK_EMPTY);
}

static void stack_test_peek(struct kunit *test) {
    hw_stack_t* stack = (hw_stack_t*)(test->priv);

    KUNIT_EXPECT_EQ(test, stack_peek(stack), 3);
    KUNIT_EXPECT_EQ(test, stack_size(stack), 3);
}

static void stack_test_peek_empty_stack(struct kunit *test) {
    hw_stack_t* stack = (hw_stack_t*)(test->priv);

    stack_pop(stack);
    stack_pop(stack);
    stack_pop(stack);
    
    KUNIT_EXPECT_EQ(test, stack_peek(stack), STACK_EMPTY);
    KUNIT_EXPECT_EQ(test, stack_size(stack), 0);
}

static void stack_test_is_empty(struct kunit *test) {
    hw_stack_t* stack = (hw_stack_t*)(test->priv);

    KUNIT_EXPECT_EQ(test, stack_is_empty(stack), 0);
    stack_clear(stack);
    KUNIT_EXPECT_EQ(test, stack_is_empty(stack), 1);
}

static void stack_test_size(struct kunit *test) {
    hw_stack_t* stack = (hw_stack_t*)(test->priv);

    KUNIT_EXPECT_EQ(test, stack_size(stack), 3);
}

static void stack_test_clear(struct kunit *test) {
    hw_stack_t* stack = (hw_stack_t*)(test->priv);

    stack_clear(stack);

    KUNIT_EXPECT_EQ(test, stack_size(stack), 0);
    KUNIT_EXPECT_EQ(test, stack_is_empty(stack), 1);
    KUNIT_EXPECT_EQ(test, stack_pop(stack), STACK_EMPTY);
    KUNIT_EXPECT_EQ(test, stack_peek(stack), STACK_EMPTY);
}

static struct kunit_case stack_test_cases[] = {
    KUNIT_CASE(stack_test_push),
    KUNIT_CASE(stack_test_pop),
    KUNIT_CASE(stack_test_pop_empty_stack),
    KUNIT_CASE(stack_test_peek),
    KUNIT_CASE(stack_test_peek_empty_stack),
    KUNIT_CASE(stack_test_is_empty),
    KUNIT_CASE(stack_test_size),
    KUNIT_CASE(stack_test_clear)
};

static struct kunit_suite stack_test_suite = {
	.name       = "stack test",
	.suite_init = stack_suite_init,
	.suite_exit = stack_suite_exit,
	.init       = stack_test_init,
	.test_cases = stack_test_cases,
};

kunit_test_suite(stack_test_suite);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Dmitry T.");
MODULE_DESCRIPTION("kernel stack test module");
MODULE_VERSION("0.0.1");