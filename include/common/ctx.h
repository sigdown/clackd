#ifndef CTX_H
#define CTX_H

#include "audio.h"
#include "fd_pool.h"

/*
 * clackd runtime context. Core of the application.
 */

struct ctx {
    struct ckd_fd_pool pool;
    struct audio_backend backend;
};

#endif
