#ifndef CKD_CTX_H
#define CKD_CTX_H

#include "ckd_err.h"

struct ckd_ctx {
    struct ckd_fd_pool *pool;
    struct ckd_err_stack *stack;
    const struct ckd_audio_backend *backend;
};

#endif