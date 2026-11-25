#ifndef CKD_ERR_H
#define CKD_ERR_H

#include <stdbool.h>
#include <stddef.h>

#define CKD_ERR_STACK_CAP 16

#define CKD_ERR_INFO(_dom, _errnum)                                            \
    ((struct ckd_err_info){.dom = (_dom),                                      \
                           .errnum = (_errnum),                                \
                           .file = __FILE__,                                   \
                           .func = __func__,                                   \
                           .line = __LINE__})

enum ckd_res {
    CKD_OK = 0,
    CKD_ERR = -1,
    CKD_AGAIN = 1,
};

enum ckd_err_dom {
    CKD_ERR_DOM_NONE = 0,
    CKD_ERR_DOM_POSIX = -1,
    CKD_ERR_DOM_FDP = -2,
    CKD_ERR_DOM_AUDIO = -3,
};

enum ckd_err_fd_pool {
    CKD_ERR_NONE = 0,
    CKD_ERR_FDP_INIT = -1,
    CKD_ERR_FDP_ADD = -2,
    CKD_ERR_FDP_POLL = -3,
};

struct ckd_err_info {
    enum ckd_err_dom dom;
    int errnum;
    const char *file;
    const char *func;
    int line;
};

struct ckd_err_stack {
    struct ckd_err_info items[CKD_ERR_STACK_CAP];
    size_t len;
    bool truncated;
};

void ckd_err_stack_init(struct ckd_err_stack *es);

void ckd_err_push(struct ckd_err_stack *es, struct ckd_err_info info);

const char *ckd_strdom(enum ckd_err_dom dom, int errnum);

const char *ckd_strerr_fd_pool(int errnum);

void ckd_backtrace(struct ckd_err_stack *es);

#endif