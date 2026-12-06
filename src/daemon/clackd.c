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
#include "ckd_evdev.h"
#include "ckd_err.h"
#include "ckd_fd_pool.h"

int main(void)
{
    struct ckd_err_stack stack;
    ckd_err_stack_init(&stack);
    
    struct ckd_ctx ctx;
    ctx.stack = stack;

    if (ckd_fd_pool_init(&ctx, 16) != CKD_OK) {
        ckd_err_stack_push(&ctx.stack, CKD_ERR_SET(CKD_EINIT_FD_POOL, ckd_strerror));
        goto out_cleanup;
    }

    if (ckd_alsa_init(&ctx) != CKD_OK) {
        ckd_err_stack_push(&ctx.stack, CKD_ERR_SET(CKD_EINIT_AUDIO_BACKEND, ckd_strerror));
        goto out_cleanup;
    }

    if (ckd_evdev_scan(&ctx) != CKD_OK) {
        ckd_err_stack_push(&ctx.stack, CKD_ERR_SET(CKD_ESCAN_EVDEV, ckd_strerror));
        goto out_cleanup;
    }

    for (;;) {
        if (ckd_fd_pool_poll(&ctx) == CKD_ERR) {
            ckd_err_stack_push(&ctx.stack, CKD_ERR_SET(CKD_ESCAN_EVDEV, ckd_strerror));
            goto out_cleanup;
        }
    }

out_cleanup:
    ckd_fd_pool_free(&ctx);
    ckd_alsa_close(&ctx.backend);
    return EXIT_FAILURE;
}
