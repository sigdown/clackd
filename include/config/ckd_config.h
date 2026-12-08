#ifndef CKD_CONFIG_H
#define CKD_CONFIG_H

#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#include "ckd_err.h"

#define CKD_OUTER_CONFSIZE 4096

enum ckd_backend_type {
    CKD_BACKEND_ALSA = 0,
    CKD_BACKEND_PIPEWIRE,
    CKD_BACKEND_OSS
};

enum ckd_config_item_type {
    CKD_CONFIG_ITEM_BACKEND = 0,
    CKD_CONFIG_ITEM_EV,
    CKD_CONFIG_ITEM_KEY,
    CKD_CONFIG_ITEM_PATH
};

struct ckd_config_item {
    enum ckd_config_item_type type;
    char *label;

    union {
        bool boolean;
        char *string;
    } value;
};

struct ckd_config_map {
    struct ckd_config_item *items;
    size_t cap;
    size_t len;
};

enum ckd_res ckd_config_alloc(struct ckd_config_map *map,
                              size_t size,
                              struct ckd_err_stack *stack);

enum ckd_res ckd_config_add(struct ckd_config_map *map,
                            struct ckd_config_item item,
                            struct ckd_err_stack *stack);

enum ckd_res ckd_config_open(FILE **file, struct ckd_err_stack *stack);

enum ckd_res ckd_config_parse(struct ckd_config_map *map, struct ckd_err_stack *stack);

#endif
