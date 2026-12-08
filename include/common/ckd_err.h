#ifndef CKD_ERR_H
#define CKD_ERR_H

#include <stdbool.h>
#include <stddef.h>

/* Error stack base capacity. */

#define CKD_ERR_STACK_CAP 32

/* Macro which sets frame into the error stack */

#define CKD_ERR_SET(_errnum, _strerror_fn)                                     \
    ((struct ckd_err_frame){                                                   \
        .errnum = (_errnum),                                                   \
        .line = __LINE__,                                                      \
        .file = __FILE__,                                                      \
        .func = __func__,                                                      \
        .strerror = (_strerror_fn),                                            \
    })

/* strerror function type definition*/

typedef const char *ckd_strerror_fn(int errnum);

/*
 * Core clackd enums. Results and errors.
 */

enum ckd_res {
    CKD_OK = 0,
    CKD_ERR = -1,
    CKD_AGAIN = 1,
};

enum ckd_err {
    CKD_ERR_NONE = 0,
    CKD_EINIT,
    CKD_EADD,
    CKD_ESCAN,
    CKD_EOPEN,
    CKD_EPARSE
};

/*
 * Error frame and stack structures.
 * Allows to store traceable error history (size is defined by CKD_ERR_STACK_CAP).
 */

struct ckd_err_frame {
    int errnum;
    int line;
    const char *file;
    const char *func;
    ckd_strerror_fn *strerror;
};

struct ckd_err_stack {
    struct ckd_err_frame frames[CKD_ERR_STACK_CAP];
    size_t len;
    bool truncated;
};

/*
 * Just initiates clackd error stack.
 */

void ckd_err_stack_init(struct ckd_err_stack *stack);

/*
 * Pushes error frame copy into the stack given by pointer.
 *
 * If the *stack is NULL, the function does not write the frame to the stack.
 *
 * Returns nothing.
 */

void ckd_err_stack_push(struct ckd_err_stack *stack,
                        const struct ckd_err_frame frame);

/*
 * A function that maps an clackd error number to constant string literal.
 */

const char *ckd_strerror(int errnum);

/*
 * Just wrap for standart strerror to provide constant string literal.
 */

const char *ckd_std_strerror_wrap(int errnum);

/*
 * Backbone of the whole error module.
 *
 * Prints all error history from top to bottom.
 *
 * Returns nothing.
 */

void ckd_backtrace(struct ckd_err_stack *stack);

#endif
