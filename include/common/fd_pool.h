#ifndef CKD_FD_POOL_H
#define CKD_FD_POOL_H

#include <sys/types.h>

#include <poll.h>
#include <stddef.h>

#define EVDEV_NAME_CAP 64

struct ctx;
struct audio_backend;

enum fd_type {
    FD_EVDEV,
    FD_INOTIFY,
};

typedef int handle_fn(const struct pollfd *pollfd,
                  const struct audio_backend *backend);

struct ckd_fd_entry {
    enum fd_type type;
    handle_fn *handle;

    union {
        struct {
            char name[EVDEV_NAME_CAP];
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

int fd_pool_init(struct ctx *ctx, const size_t cap);

int fd_pool_add(struct ctx *ctx,
                             const struct ckd_fd_entry entry,
                             const struct pollfd pollfd);

int fd_pool_poll(struct ctx *ctx);

void fd_pool_deinit(struct ctx *ctx);

#endif
