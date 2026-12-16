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
#include "ckd_config.h"
#include "ckd_config_err.h"

int main(void)
{
    struct ckd_err_stack stack;
    ckd_err_stack_init(&stack);
    
    struct ckd_ctx ctx;
    ctx.stack = stack;

    if (ckd_config_parse(NULL, &ctx.stack) != CKD_OK) {
        ckd_err_stack_push(&ctx.stack,
                           CKD_ERR_SET(CKD_CONFIG_EPARSE, ckd_strerror));
        ckd_backtrace(&ctx.stack);
        return EXIT_FAILURE;
    }

    if (ckd_fd_pool_init(&ctx, 16) != CKD_OK) {
        ckd_err_stack_push(&ctx.stack, CKD_ERR_SET(CKD_EINIT, ckd_strerror));
        goto out_cleanup;
    }

    if (ckd_alsa_init(&ctx) != CKD_OK) {
        ckd_err_stack_push(&ctx.stack, CKD_ERR_SET(CKD_EINIT, ckd_strerror));
        goto out_cleanup;
    }

    if (ckd_evdev_scan(&ctx) != CKD_OK) {
        ckd_err_stack_push(&ctx.stack, CKD_ERR_SET(CKD_ESCAN, ckd_strerror));
        goto out_cleanup;
    }

    for (;;) {
        if (ckd_fd_pool_poll(&ctx) == CKD_ERR) {
            ckd_err_stack_push(&ctx.stack, CKD_ERR_SET(CKD_ESCAN, ckd_strerror));
            goto out_cleanup;
        }
    }

out_cleanup:
    ckd_fd_pool_free(&ctx);
    ckd_alsa_close(&ctx.backend);
    ckd_backtrace(&stack);
    return EXIT_FAILURE;
}
