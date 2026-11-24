#include "ckd_err.h"
#include "ckd_log.h"
#include <sys/poll.h>
#define _POSIX_C_SOURCE 200809L

#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <errno.h>

#include "ckd_fd_pool.h"

enum ckd_res
ckd_fd_pool_init(struct ckd_fd_pool *fdp, size_t cap, struct ckd_err_stack *es)
{
    int code = 0;

    struct ckd_fd_entry *tmp_entry = malloc(sizeof(struct ckd_fd_entry) * cap);

    if (!tmp_entry) {
        ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, code));
        return CKD_ERR;
    }

    struct pollfd *tmp_pfd = malloc(sizeof(struct pollfd) * cap);

    if (!tmp_pfd) {
        ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, errno));
        return CKD_ERR;
    }

    *fdp = (struct ckd_fd_pool){
        .entries = tmp_entry, .fds = tmp_pfd, .cap = cap, .len = 0};

    return CKD_OK;
}

enum ckd_res ckd_fd_pool_add(struct ckd_fd_pool *fdp,
                             struct ckd_fd_entry e,
                             struct pollfd pfd,
                             struct ckd_err_stack *es)
{
    if (fdp->len == fdp->cap) {
        size_t new_cap = fdp->cap * 2;

        struct ckd_fd_entry *tmp_entry =
            realloc(fdp->entries, sizeof(struct ckd_fd_entry) * new_cap);

        if (!tmp_entry) {
            ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, errno));
            return CKD_ERR;
        }

        fdp->entries = tmp_entry;

        struct pollfd *tmp_pfd =
            realloc(fdp->fds, sizeof(struct pollfd) * new_cap);

        if (!tmp_pfd) {
            ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, errno));
            return CKD_ERR;
        }

        fdp->fds = tmp_pfd;
        fdp->cap = new_cap;
    }

    fdp->entries[fdp->len] = e;
    fdp->fds[fdp->len] = pfd;
    fdp->len += 1;

    return CKD_OK;
}

enum ckd_res ckd_fd_pool_poll(struct ckd_fd_pool *fdp, struct ckd_err_stack *es)
{
    int ret;

    while (1) {
        ret = poll(fdp->fds, 0, 1000);

        if (ret == -1)
            ckd_fault_log("poll", CKD_ERR_DOM_POSIX, errno);
        else if (ret != 0)
            ckd_fault_log("timeout", CKD_ERR_DOM_POSIX, errno);

        for (size_t i = 0; i < fdp->len; ++i) {
            if (fdp->fds[i].revents & POLLIN) {
                ckd_fault_log("poll in!", CKD_ERR_DOM_POSIX, errno);
            }
        }
    }

    return CKD_OK;
}

void ckd_fd_pool_free(struct ckd_fd_pool *fdp)
{
    for (size_t i = 0; i < fdp->len; ++i) {
        struct pollfd *cur_pfd = &fdp->fds[i];
        close(cur_pfd->fd);
    }

    free(fdp->entries);
    free(fdp->fds);

    *fdp =
        (struct ckd_fd_pool){.entries = NULL, .fds = NULL, .cap = 0, .len = 0};
}
