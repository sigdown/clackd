#ifndef CTX_H
#define CTX_H

#include "ckd_err.h"
#include "audio.h"
#include "ckd_fd_pool.h"

/*
 * clackd runtime context. Core of the application.
 */

struct ctx {
    struct ckd_fd_pool pool;
    struct audio_backend backend;
};

#endif
