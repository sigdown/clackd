#include <alsa/asoundlib.h>
#include <stdlib.h>
#include <sys/inotify.h>
#include <linux/input.h>

#include <fcntl.h>
#include <stdint.h>
#include <sys/poll.h>
#include <unistd.h>
#include <errno.h>

#include "ckd_alsa.h"
#include "ckd_ctx.h"
#include "ckd_dev.h"
#include "ckd_err.h"
#include "ckd_event.h"
#include "ckd_fd_pool.h"
#include "ckd_audio.h"

int main(void)
{
    struct ckd_err_stack stack;
    ckd_err_stack_init(&stack);

    struct ckd_fd_pool pool;

    struct ckd_alsa_cfg cfg = {.rate = 44100,
                               .channels = 1,
                               .latency = 0,
                               .name = "default",
                               .access = SND_PCM_ACCESS_RW_INTERLEAVED,
                               .stream = SND_PCM_STREAM_PLAYBACK,
                               .format = SND_PCM_FORMAT_S16_LE};
    
    struct ckd_audio_ops ops = {.play = ckd_alsa_play, .close = ckd_alsa_close};

    struct ckd_audio_backend alsa_backend;

    if (ckd_alsa_init(&alsa_backend, &cfg, &ops) != CKD_OK)
        goto out_cleanup;

    if (ckd_fd_pool_init(&pool, 8, &err) != CKD_OK) {
        ckd_err_push(&err, CKD_ERR_INFO(CKD_ERR_DOM_FDP, CKD_ERR_FDP_INIT));
        goto out_cleanup;
    }

    int inot_fd = inotify_init1(O_NONBLOCK | IN_CLOEXEC);

    if (inot_fd == -1) {
        ckd_err_push(&err, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, errno));
        goto out_cleanup;
    }

    int wd = inotify_add_watch(inot_fd, "/dev/input/", IN_OPEN | IN_DELETE);

    if (wd == -1) {
        ckd_err_push(&err, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, errno));
        close(inot_fd);
        goto out_cleanup;
    }

    struct ckd_fd_entry entry = {.type = CKD_FD_INOTIFY,
                                 .handle = ckd_evdev_handle,
                                 .opt.inotify.wd = wd};

    struct pollfd pfd = {.fd = inot_fd, .events = POLLIN};

    if (ckd_fd_pool_add(&pool, entry, pfd, &err) != CKD_OK) {
        ckd_err_push(&err, CKD_ERR_INFO(CKD_ERR_DOM_FDP, CKD_ERR_FDP_ADD));
        close(inot_fd);
        goto out_cleanup;
    }

    if (ckd_evdev_scan(&pool, ckd_alsa_click, &ctx , &err) != CKD_OK) {
        ckd_err_push(&err, CKD_ERR_INFO(CKD_ERR_DOM_FDP, CKD_ERR_FDP_INIT));
        close(inot_fd);
        goto out_cleanup;
    }

    for (;;) {
        if (ckd_fd_pool_poll(&pool, &err) == CKD_ERR) {
            ckd_err_push(&err, CKD_ERR_INFO(CKD_ERR_DOM_FDP, CKD_ERR_FDP_POLL));
            close(inot_fd);
            goto out_cleanup;
        }
    }

out_cleanup:
    ckd_fd_pool_free(&pool);
    ckd_alsa_close(&ctx);
    ckd_backtrace(&err);
    return EXIT_FAILURE;
}
