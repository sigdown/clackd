#ifndef CKD_DEV_H
#define CKD_DEV_H

#include <poll.h>
#include <stddef.h>
#include <sys/types.h>
#include <dirent.h>

#include "ckd_log.h"

#define CKD_DEV_PATH_SIZE 32
#define CKD_DEV_NAME_SIZE 64

#define CKD_DEV_CHECK_BIT (bit, arr) ((arr)[bit / 8] & (1 << ((bit) % 8)))

struct ckd_dev_meta {
    char path[CKD_DEV_PATH_SIZE];
    char name[CKD_DEV_NAME_SIZE];
    dev_t rdev;
};

struct ckd_dev_pool {
    struct pollfd *fds;
    struct ckd_dev_meta *meta;
    size_t cap;
    size_t len;
};

enum ckd_res ckd_dev_pool_init(struct ckd_dev_pool *dp, size_t init_size, struct ckd_err_stack *st);

enum ckd_res ckd_dev_pool_add(struct ckd_dev_pool *dp, const struct pollfd pfd, const struct ckd_dev_meta dm, struct ckd_err_stack *st);

enum ckd_res ckd_dev_pool_scan(struct ckd_dev_pool *dp, struct ckd_err_stack *st);

bool ckd_dev_filter(int fd);

void ckd_dev_pool_free(struct ckd_dev_pool *dp);

#endif