#include <stdlib.h>
#include <errno.h>

#include "ckd_config.h"
#include "ckd_err.h"

enum ckd_res ckd_config_alloc(struct ckd_config_map *map,
                             size_t size,
                             struct ckd_err_stack *stack)
{
    map->items =
        (struct ckd_config_item *)calloc(size, sizeof(struct ckd_config_item));

    if (!map->items) {
        ckd_err_stack_push(stack, CKD_ERR_SET(errno, ckd_std_strerror_wrap));
        return CKD_ERR;
    }

    return CKD_OK;
}
