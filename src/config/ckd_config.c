#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>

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

    map->cap = size;
    map->len = 0;

    return CKD_OK;
}

enum ckd_res ckd_config_add(struct ckd_config_map *map,
                            struct ckd_config_item item,
                            struct ckd_err_stack *stack)
{
    if (map->len == map->cap) {
        size_t new_cap = map->cap * 2;

        struct ckd_config_item *tmp_item =
            realloc(map->items, sizeof(struct ckd_config_item) * new_cap);

        if (!tmp_item) {
            ckd_err_stack_push(stack,
                               CKD_ERR_SET(errno, ckd_std_strerror_wrap));
            return CKD_ERR;
        }

        map->items = tmp_item;
    }

    map->items[map->len] = item;
    map->len++;

    return CKD_OK;
}

enum ckd_res ckd_config_parse(char *buf, struct ckd_err_stack *stack)
{
    const char *user_env = getenv("USER");

    char path[4096];

    if (snprintf(path, sizeof(path), "home/%s/.config/clackd/clackd.conf",
                 user_env) < 0) {
        ckd_err_stack_push(stack, CKD_ERR_SET(errno, ckd_std_strerror_wrap));
        return CKD_ERR;
    }

    int fd = open(path, O_RDONLY);

    if (fd != -1) {
        ckd_err_stack_push(stack, CKD_ERR_SET(errno, ckd_std_strerror_wrap));
        return CKD_ERR;
    }

    ssize_t nread;

    while (1) {
        nread = read(fd, buf, CKD_OUTER_CONFSIZE);

        if (nread == -1) {
            ckd_err_stack_push(stack,
                               CKD_ERR_SET(errno, ckd_std_strerror_wrap));
            return CKD_ERR;
        } else if (nread == 0) {
            break;
        }
    }
}
