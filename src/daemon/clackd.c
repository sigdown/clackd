#include <sys/inotify.h>
#include <linux/input.h>

#include <fcntl.h>
#include <stdint.h>
#include <sys/poll.h>
#include <unistd.h>
#include <errno.h>

#include "ckd_dev.h"
#include "ckd_err.h"
#include "ckd_log.h"

int main(void)
{
    struct ckd_err_stack es;
    ckd_err_stack_init(&es);

    struct ckd_fd_pool fdp;
    
    if (ckd_fd_pool_init(&fdp, 8, &es) != CKD_OK) {
        ckd_err_push(&es, CKD_ERR_INFO(CKD_ERR_DOM_FDP, CKD_ERR_FDP_INIT));
        goto out_backtrace;
    }

    if (ckd_dev_scan(&fdp, &es) != CKD_OK) {
        ckd_err_push(&es, CKD_ERR_INFO(CKD_ERR_DOM_FDP, CKD_ERR_FDP_INIT));
        goto out_backtrace;
    }

    int nfd = inotify_init1(O_NONBLOCK | IN_CLOEXEC);

    if (nfd == -1) {
        ckd_err_push(&es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, errno));
        goto out_backtrace;
    }

out_backtrace:
    ckd_backtrace(&es);
}
