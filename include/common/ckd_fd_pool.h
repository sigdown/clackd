#ifndef CKD_FD_POOL_H
#define CKD_FD_POOL_H

#include <sys/types.h>

#include <poll.h>
#include <stddef.h>

#include "ckd_err.h"

enum ckd_fd_type {
    CKD_FD_EVDEV,
    CKD_FD_INOTIFY,
};

struct ckd_fd_entry {
    enum ckd_fd_type type;
    enum ckd_res (*handle)(struct pollfd *pfd,
                           struct ckd_fd_entry *fde,
                           struct ckd_err_stack *st);

    union {
        struct {
            char name[128];
            dev_t rdev;

            enum ckd_res (*on_click)(void *ctx, struct ckd_err_stack *es);
            void *ctx;
        } evdev;

        struct {
            int wd;
        } inotify;
    } opt;
};

struct ckd_fd_pool {
    struct ckd_fd_entry *entries;
    struct pollfd *fds;
    size_t cap;
    size_t len;
};

enum ckd_res
ckd_fd_pool_init(struct ckd_fd_pool *fdp, size_t cap, struct ckd_err_stack *es);

enum ckd_res ckd_fd_pool_add(struct ckd_fd_pool *fdp,
                             struct ckd_fd_entry fde,
                             struct pollfd pfd,
                             struct ckd_err_stack *es);

enum ckd_res ckd_fd_pool_poll(struct ckd_fd_pool *fdp,
                              struct ckd_err_stack *es);

void ckd_fd_pool_free(struct ckd_fd_pool *fdp);

#endif
