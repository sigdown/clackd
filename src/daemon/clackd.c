#include <sys/inotify.h>
#include <linux/input.h>

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <stdint.h>
#include <sys/poll.h>
#include <unistd.h>

#include "ckd_dev.h"
#include "ckd_print.h"

int main(void)
{
    struct ckd_err_stack es;
    ckd_err_stack_init(&es);

    int fd = inotify_init1(O_NONBLOCK | IN_CLOEXEC);
    int code = inotify_add_watch(fd, "/dev/input", IN_CREATE | IN_DELETE);

    if (code == -1) {
        return EXIT_FAILURE;
    }

    struct pollfd ipfd = {.fd = fd, .events = POLLIN};
    struct inotify_event inev;

    bool event = false;

    while (1) {
        int val = poll(&ipfd, 1, 1000);

        if (val < 0) {
            return EXIT_FAILURE;
        }

        if (ipfd.revents & POLLIN) {
            event = true;
            char drain[4096];
            while (read(ipfd.fd, drain, sizeof(drain)) > 0) {
            }
        }

        if (event) {
            printf("event now!\n");
            event = false;
        }
    }

    struct ckd_dev_pool dp;
    if (ckd_dev_pool_init(&dp, 8, &es) != CKD_OK) {
        ckd_err_push(&es, CKD_ERR_INFO(CKD_ERR_DOM_COMMON, CKD_ERR_DP_INIT));
        goto out_backtrace;
    }

    if (ckd_dev_pool_scan(&dp, &es) != CKD_OK) {
        ckd_err_push(&es, CKD_ERR_INFO(CKD_ERR_DOM_COMMON, CKD_ERR_DP_SCAN));
        goto out_backtrace;
    }

    ckd_dev_pool_print(&dp);

out_backtrace:
    ckd_backtrace(&es);
}
