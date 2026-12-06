#ifndef CKD_FD_POOL_H
#define CKD_FD_POOL_H

#include <sys/types.h>

#include <poll.h>
#include <stddef.h>

#include "ckd_err.h"

#define CKD_EVDEV_NAME_CAP 64

struct ckd_ctx;

struct ckd_audio_backend;

enum ckd_fd_type {
    CKD_FD_EVDEV,
    CKD_FD_INOTIFY,
};

struct ckd_fd_entry;

typedef enum ckd_res ckd_handle_fn(const struct pollfd *pollfd,
                                   const struct ckd_audio_backend *backend,
                                   struct ckd_err_stack *stack);

struct ckd_fd_entry {
    enum ckd_fd_type type;
    ckd_handle_fn *handle;

    union {
        struct {
            char name[CKD_EVDEV_NAME_CAP];
            dev_t rdev;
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

enum ckd_res ckd_fd_pool_init(struct ckd_ctx *ctx, const size_t cap);

enum ckd_res ckd_fd_pool_add(struct ckd_ctx *ctx,
                             const struct ckd_fd_entry entry,
                             const struct pollfd pollfd);

enum ckd_res ckd_fd_pool_poll(struct ckd_ctx *ctx);

void ckd_fd_pool_free(struct ckd_ctx *ctx);

#endif
