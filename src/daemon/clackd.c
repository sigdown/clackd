#include <alsa/asoundlib.h>
#include <stdlib.h>
#include <sys/inotify.h>
#include <linux/input.h>

#include <fcntl.h>
#include <stdint.h>
#include <sys/poll.h>
#include <unistd.h>

#include "ckd_alsa.h"
#include "ckd_ctx.h"
#include "ckd_dev.h"
#include "ckd_err.h"
#include "ckd_fd_pool.h"
#include "ckd_audio.h"

int main(void)
{
    struct ckd_err_stack stack;

    struct ckd_fd_pool pool;

    struct ckd_audio_backend alsa_backend;
    
    struct ckd_audio_ops ops;
    
    struct ckd_alsa_ctx alsa_ctx;
    
    alsa_backend.ops = &ops;
    alsa_backend.audio_ctx = (void *)&alsa_ctx;
    
    struct ckd_ctx ctx = {.stack = &stack, .pool = &pool, .backend = &alsa_backend};

    ckd_err_stack_init(ctx.stack);

    if (ckd_fd_pool_init(&ctx, 16) != CKD_OK) {
        ckd_err_stack_push(ctx.stack, CKD_ERR_SET(CKD_EINIT_FD_POOL, ckd_strerror));
        goto out_cleanup;
    }

    if (ckd_alsa_init(&ctx) != CKD_OK) {
        ckd_err_stack_push(ctx.stack, CKD_ERR_SET(CKD_EINIT_AUDIO_BACKEND, ckd_strerror));
        goto out_cleanup;
    }

    if (ckd_evdev_scan(&ctx) != CKD_OK) {
        ckd_err_stack_push(ctx.stack, CKD_ERR_SET(CKD_ESCAN_EVDEV, ckd_strerror));
        goto out_cleanup;
    }

    for (;;) {
        if (ckd_fd_pool_poll(&ctx) == CKD_ERR) {
            ckd_err_stack_push(ctx.stack, CKD_ERR_SET(CKD_ESCAN_EVDEV, ckd_strerror));
            goto out_cleanup;
        }
    }

out_cleanup:
    ckd_fd_pool_free(&ctx);
    ckd_alsa_close(&ctx);
    return EXIT_FAILURE;
}
