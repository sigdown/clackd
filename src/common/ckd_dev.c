#include <errno.h>
#include <stdlib.h>

#include "ckd_dev.h"
#include "ckd_log.h"

void ckd_dev_pool_init(struct ckd_dev_pool *dp)
{
    dp->devs = NULL;
    dp->cap = 0;
    dp->len = 0;
}

enum ckd_res ckd_dev_pool_add(struct ckd_dev_pool *dp, struct ckd_input_dev dev, struct ckd_err_stack *st)
{
    if (dp->len + 1 > dp->cap) {
        struct ckd_input_dev *tmp = realloc(dp->devs, sizeof(struct ckd_input_dev));
        int code = errno;
        
        if (!tmp) {
            ckd_err_push(st, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, code));
            return CKD_ERR;
        }

        dp->devs = tmp;
        dp->cap += 1;
    }

    dp->devs[dp->len] = dev;
    dp->len += 1;

    return CKD_OK;
}