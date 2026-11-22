#define _POSIX_C_SOURCE 200809L

#include <stdlib.h>
#include <errno.h>

#include "ckd_fd_pool.h"

enum ckd_res ckd_fd_pool_init(struct ckd_fd_pool *fdp,
                      size_t size,
                      struct ckd_err_stack *es)
{
    int code = 0;

    struct ckd_fd_entry *tmp_entry = malloc(sizeof(struct ckd_fd_entry) * size);

    if (!tmp_entry) {
        code = errno;

        ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, code));
        return CKD_ERR;
    }

    *fdp = (struct ckd_fd_pool){.entries = tmp_entry, .cap = size, .len = 0};

    return CKD_OK;
}    