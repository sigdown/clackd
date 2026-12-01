#ifndef CKD_DEV_H
#define CKD_DEV_H

#include <poll.h>
#include <sys/types.h>
#include <stdbool.h>
#include <stddef.h>
#include <dirent.h>

#include "ckd_ctx.h"

#define CKD_DEV_NAME_LEN 128

#define CKD_DEV_CHECK_BIT(bit, arr) ((arr)[bit / 8] & (1 << ((bit) % 8)))

enum ckd_res ckd_evdev_scan(struct ckd_ctx *ctx);

enum ckd_res ckd_evdev_check(int fd, bool *ok);

#endif
