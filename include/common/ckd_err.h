#ifndef CKD_ERR_H
#define CKD_ERR_H

#include <stdbool.h>
#include <stddef.h>

#define CKD_ERR_STACK_CAP 32

#define CKD_ERR_SET(_errnum, _strerrnum_fn)                                    \
    ((struct ckd_err_frame){                                                   \
        .errnum = _errnum,                                                     \
        .line = __LINE__,                                                      \
        .file = __FILE__,                                                      \
        .func = __FUNC__,                                                      \
        .ckd_strerror_fn = _strerror_fn,                                       \
    })

typedef const char *ckd_strerror_fn(int errnum);

enum ckd_res {
    CKD_OK = 0,
    CKD_ERR = -1,
    CKD_AGAIN = 1,
};

enum ckd_err { CKD_ERR_NONE = 0 };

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

void ckd_err_stack_init(struct ckd_err_stack *stack);

void ckd_err_stack_push(struct ckd_err_stack *stack,
                        struct ckd_err_frame frame);

#endif
