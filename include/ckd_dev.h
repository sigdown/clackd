#ifndef CKD_DEV_H
#define CKD_DEV_H

#include <poll.h>
#include <sys/types.h>
#include <stdbool.h>
#include <stddef.h>
#include <dirent.h>

#include "ckd_err.h"

#define CKD_DEV_NAME_LEN 256

#define CKD_DEV_CHECK_BIT(bit, arr)((arr)[bit / 8] & (1 << ((bit) % 8)))

enum ckd_res ckd_dev_pool_scan(struct ckd_dev_pool *dp,
                               struct ckd_err_stack *es);

enum ckd_res ckd_dev_check(int fd, bool *ok);

void ckd_dev_pool_free(struct ckd_dev_pool *dp);

#endif
