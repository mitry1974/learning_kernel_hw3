#ifndef _STACK_RESULT_H
#define _STACK_RESULT_H

enum stack_ops_result_t {
    STACK_OK = 0,
    STACK_EMPTY = -1,
    STACK_NOMEM = -2,
    STACK_INVALID = -3
};

#endif // _STACK_RESULT_H