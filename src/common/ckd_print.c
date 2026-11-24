#include <stddef.h>
#include <stdio.h>

#include "ckd_print.h"
#include "ckd_fd_pool.h"

void ckd_fd_pool_print(const struct ckd_fd_pool *fdp)
{
    for (size_t i = 0; i < fdp->len; ++i) {
        struct ckd_fd_entry *cur = &fdp->entries[i];
        if (cur->type == CKD_FD_EVDEV) {
            printf("%zu: %s\n", cur->opt.evdev.rdev, cur->opt.evdev.name);
        }
    }
}    