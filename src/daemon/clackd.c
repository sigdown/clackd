#include <sys/inotify.h>
#include <linux/input.h>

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

    struct ckd_fd_pool fdp;
    
    if (ckd_fd_pool_init(&fdp, 8, &es) != CKD_OK) {
        ckd_err_push(&es, CKD_ERR_INFO(0, 0));
        goto out_backtrace;
    }

    if (ckd_dev_scan(&fdp, &es) != CKD_OK) {
        ckd_err_push(&es, CKD_ERR_INFO(0, 0));
        goto out_backtrace;
    }

    ckd_dev_pool_print(&fdp);

out_backtrace:
    ckd_backtrace(&es);
}
