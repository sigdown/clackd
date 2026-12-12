#ifndef CKD_CONFIG_H
#define CKD_CONFIG_H

#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#include "ckd_err.h"

enum ckd_config_opt_id {
    CKD_OPT_BACKEND = 0,
    CKD_OPT_VOLUME,
    CKD_OPT_ACTION
};

enum ckd_config_backend_id {
    CKD_BACKEND_AUTO = 0,
    CKD_BACKEND_ALSA,
    CKD_BACKEND_OSS
};

enum ckd_config_act_id {
    CKD_ACT_PRESS = 0,
    CKD_ACT_RELEASE,
    CKD_ACT_REPEAT
};

enum ckd_config_line_type {
    CKD_CONFIG_LINE_COMMENT = 0,
    CKD_CONFIG_LINE_PARAM,
    CKD_CONFIG_LINE_JUNK
};

enum ckd_config_param_type {
    CKD_CONFIG_PARAM_BACKEND = 0,
    CKD_CONFIG_PARAM_BIND,
    CKD_CONFIG_PARAM_INV
};

enum ckd_config_item_type {
    CKD_CONFIG_ITEM_BACKEND = 0,
    CKD_CONFIG_ITEM_EVENT,
    CKD_CONFIG_ITEM_CODE,
    CKD_CONFIG_ITEM_BIND,
};

struct ckd_config_item {
    char *key;
    enum ckd_config_item_type type;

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
