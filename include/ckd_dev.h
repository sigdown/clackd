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

enum ckd_fd_type {
    CKD_FD_DEV,
    CKD_FD_INOTIFY
};

struct ckd_dev_node {
    char name[CKD_DEV_NAME_LEN];
    dev_t rdev;
};

struct ckd_fd_entry {
    struct pollfd pfd;
    enum ckd_fd_type type;

    struct dev_node *dev;
};

struct ckd_fd_pool {
    struct ckd_fd_entry *fds;
    size_t cap;
    size_t len;
};

struct ckd_dev_pool {
    struct pollfd *fds;
    struct ckd_dev_meta *meta;
    size_t cap;
    size_t len;
};

enum ckd_res ckd_dev_pool_init(struct ckd_dev_pool *dp,
                               size_t init_size,
                               struct ckd_err_stack *es);

enum ckd_res ckd_dev_pool_add(struct ckd_dev_pool *dp,
                              const struct pollfd pfd,
                              const struct ckd_dev_meta dm,
                              struct ckd_err_stack *es);

enum ckd_res ckd_dev_pool_scan(struct ckd_dev_pool *dp,
                               struct ckd_err_stack *es);

enum ckd_res ckd_dev_check(int fd, bool *ok);

void ckd_dev_pool_free(struct ckd_dev_pool *dp);

#endif
