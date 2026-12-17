#ifndef CKD_CONFIG_H
#define CKD_CONFIG_H

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "ckd_err.h"

enum ckd_config_line_type {
    CKD_CONFIG_LINE_COMMENT,
    CKD_CONFIG_LINE_PARAM,
    CKD_CONFIG_LINE_JUNK
};

enum ckd_config_param {
    CKD_CONFIG_PARAM_BACKEND,
    CKD_CONFIG_PARAM_VOLUME,
};

enum ckd_config_action {
    CKD_CONFIG_ACTION_PRESS,
    CKD_CONFIG_ACTION_REL,
    CKD_CONFIG_ACTION_REPEAT
};

struct ckd_config_pair {
    char *key;
    char *value;
};

struct ckd_config_item {
    char *key;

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

enum ckd_res ckd_config_parse(struct ckd_config_map *map,
                              struct ckd_err_stack *stack);

#endif
