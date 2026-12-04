#ifndef CKD_CTX_H
#define CKD_CTX_H

#include "ckd_err.h"
#include "ckd_audio.h"
#include "ckd_fd_pool.h"

/*
 * clackd runtime context. Core of the application.
 */

struct ckd_ctx {
    struct ckd_fd_pool pool;
    struct ckd_err_stack stack;
    struct ckd_audio_backend backend;
};

#endif
