#include <bits/types/struct_timeval.h>
#include <linux/input.h>
#include <fcntl.h>
#include <stdint.h>

#include "ckd_dev.h"
#include "ckd_print.h"

int main(void)
{
    struct ckd_err_stack es;
    ckd_err_stack_init(&es);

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
