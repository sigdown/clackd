#include "ckd_print.h"
#include <stddef.h>
#include <stdio.h>

void ckd_dev_pool_print(const struct ckd_dev_pool *dp)
{
    printf("Device pool list\n");
    for (size_t i = 0; i < dp->len; ++i) {
        printf("  [%zu] %s; rdev: %lu\n", i, dp->meta[i].name,
               dp->meta[i].rdev);
    }
}
