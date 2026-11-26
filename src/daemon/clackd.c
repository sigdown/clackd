#include <stdlib.h>
#include <sys/inotify.h>
#include <linux/input.h>

#include <fcntl.h>
#include <stdint.h>
#include <sys/poll.h>
#include <unistd.h>
#include <errno.h>

#include "ckd_dev.h"
#include "ckd_err.h"
#include "ckd_event.h"
#include "ckd_fd_pool.h"
#include "ckd_audio.h"

int main(void)
{
    struct ckd_err_stack es;
    ckd_err_stack_init(&es);

    struct ckd_fd_pool fdp;

    /*
     * Checking ALSA integration
     */

    struct ckd_alsa_cfg cfg = {
        
    }

    if (ckd_fd_pool_init(&fdp, 8, &es) != CKD_OK) {
        ckd_err_push(&es, CKD_ERR_INFO(CKD_ERR_DOM_FDP, CKD_ERR_FDP_INIT));
        goto out_cleanup;
    }

    int inot_fd = inotify_init1(O_NONBLOCK | IN_CLOEXEC);

    if (inot_fd == -1) {
        ckd_err_push(&es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, errno));
        goto out_cleanup;
    }

    int wd = inotify_add_watch(inot_fd, "/dev/input/", IN_OPEN | IN_DELETE);

    if (wd == -1) {
        ckd_err_push(&es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, errno));
        close(inot_fd);
        goto out_cleanup;
    }

    struct ckd_fd_entry entry = {.type = CKD_FD_INOTIFY,
                                 .handle = ckd_inotify_handle,
                                 .opt.inotify.wd = wd};

    struct pollfd pfd = {.fd = inot_fd, .events = POLLIN};

    if (ckd_fd_pool_add(&fdp, entry, pfd, &es) != CKD_OK) {
        ckd_err_push(&es, CKD_ERR_INFO(CKD_ERR_DOM_FDP, CKD_ERR_FDP_ADD));
        close(inot_fd);
        goto out_cleanup;
    }

    if (ckd_evdev_scan(&fdp, &es) != CKD_OK) {
        ckd_err_push(&es, CKD_ERR_INFO(CKD_ERR_DOM_FDP, CKD_ERR_FDP_INIT));
        close(inot_fd);
        goto out_cleanup;
    }

    for (;;) {
        if (ckd_fd_pool_poll(&fdp, &es) == CKD_ERR) {
            ckd_err_push(&es, CKD_ERR_INFO(CKD_ERR_DOM_FDP, CKD_ERR_FDP_POLL));
            close(inot_fd);
            goto out_cleanup;
        }
    }

out_cleanup:
    ckd_fd_pool_free(&fdp);
    ckd_backtrace(&es);
    return EXIT_FAILURE;
}
