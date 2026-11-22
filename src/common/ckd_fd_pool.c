#include <unistd.h>
#define _POSIX_C_SOURCE 200809L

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
        code = errno;

        ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, code));
        return CKD_ERR;
    }

    *fdp = (struct ckd_fd_pool){.entries = tmp_entry, .cap = cap, .len = 0};

    return CKD_OK;
}

enum ckd_res ckd_fd_pool_add(struct ckd_fd_pool *fdp,
                             struct ckd_fd_entry e,
                             struct ckd_err_stack *es)
{
    if (fdp->len == fdp->cap) {
        int code = 0;
        size_t new_cap = fdp->cap * 2;

        struct ckd_fd_entry *tmp_entry =
            realloc(fdp->entries, sizeof(struct ckd_fd_entry) * new_cap);

        if (!tmp_entry) {
            code = errno;

            ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, code));
            return CKD_ERR;
        }

        fdp->entries = tmp_entry;
        fdp->cap = new_cap;
    }

    fdp->entries[fdp->len] = e;
    fdp->len += 1;

    return CKD_OK;
}

void ckd_fd_pool_free(struct ckd_fd_pool *fdp)
{
    for (size_t i = 0; i < fdp->len; ++i) {
        struct ckd_fd_entry *cur_entry = &fdp->entries[i];
        close(cur_entry->pfd.fd);
    }

    free(fdp->entries);
    
    fdp->entries = NULL;
    fdp->cap = 0;
    fdp->len = 0;
}    