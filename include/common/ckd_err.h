#ifndef CKD_ERR_H
#define CKD_ERR_H

#include <stdbool.h>
#include <stddef.h>

#define CKD_ERR_STACK_CAP 32

#define CKD_ERR_SET(_errnum, _strerror_fn)                                     \
    ((struct ckd_err_frame){                                                   \
        .errnum = (_errnum),                                                   \
        .line = __LINE__,                                                      \
        .file = __FILE__,                                                      \
        .func = __func__,                                                      \
        .strerror = (_strerror_fn),                                            \
    })

typedef const char *ckd_strerror_fn(int errnum);

enum ckd_res {
    CKD_OK = 0,
    CKD_ERR = -1,
    CKD_AGAIN = 1,
};

enum ckd_err {
    CKD_ERR_NONE = 0,
    CKD_EINIT_FD_POOL,
    CKD_EADD_FD_POOL,
    CKD_EINIT_AUDIO_BACKEND,
    CKD_ESCAN_EVDEV,
};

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
                        const struct ckd_err_frame frame);

const char *ckd_strerror(int errnum);

const char *ckd_std_strerror_wrap(int errnum);

#endif
