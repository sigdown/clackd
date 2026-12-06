#ifndef CKD_EVDEV_H
#define CKD_EVDEV_H

#include <poll.h>
#include <sys/types.h>
#include <stdbool.h>
#include <stddef.h>
#include <dirent.h>

#include "ckd_err.h"

struct ckd_ctx;

/*
 * evdev name length.
 */

#define CKD_EVDEV_NAME_LEN 128

/*
 * Definition for the bit check funсtion. Helps to separate event devices from each other.
 */

#define CKD_DEV_CHECK_BIT(bit, arr) ((arr)[bit / 8] & (1 << ((bit) % 8)))

/*
 * evdev scan function.
 * 
 * Scans /dev/input to form pool of diverse file descriptors (mouses, keyboards, etc.).
 * 
 * Returns CKD_OK on success and CKD_ERR on error. Writes details into the error stack.
 */

enum ckd_res ckd_evdev_scan(struct ckd_ctx *ctx);

/* Function checking evdev type 
 * 
 * Returns CKD_OK on success and CKD_ERR on error. Writes details into the error stack.
 */

enum ckd_res ckd_evdev_check(int fd, bool *ok);

#endif
