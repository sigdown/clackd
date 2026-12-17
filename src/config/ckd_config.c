#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>

#include <libevdev/libevdev.h>

#include "ckd_config.h"
#include "ckd_config_err.h"
#include "ckd_err.h"

static const char *valid_params[] = {[CKD_CONFIG_PARAM_BACKEND] = "backend",
                                     [CKD_CONFIG_PARAM_VOLUME] = "volume"};

const char *valid_actions[] = {[CKD_CONFIG_ACTION_PRESS] = "press",
                               [CKD_CONFIG_ACTION_REL] = "release",
                               [CKD_CONFIG_ACTION_REPEAT] = "repeat"};

static enum ckd_res config_line_split(char line[],
                                      struct ckd_config_pair *pair,
                                      struct ckd_err_stack *stack)
{
    char *sep = strchr(line, '=');
    if (!sep) {
        ckd_err_stack_push(stack, CKD_ERR_SET(CKD_CONFIG_EJUNKLINE, ckd_config_strerror));
        return CKD_ERR;
    }
    
    *sep = '\0';
    char *left = line;
    char *right = sep + 1;
    
    pair->key = strdup(left);
    
    if (!pair->key) {
        ckd_err_stack_push(stack, CKD_ERR_SET(errno, ckd_std_strerror_wrap));
        return CKD_ERR;
    }
    
    pair->value = strdup(right);
    
    if (!pair->value) {
        ckd_err_stack_push(stack, CKD_ERR_SET(errno, ckd_std_strerror_wrap));
        return CKD_ERR;
    }
    
    return CKD_OK;
}

static void pair_free(struct ckd_config_pair *pair)
{
    free(pair->key);
    free(pair->value);
    pair->key = NULL;
    pair->value = NULL;
}

static enum ckd_config_line_type config_line_check(char line[])
{
    size_t eq_size = 0;

    for (size_t i = 0; i < strlen(line); ++i) {
        if (line[i] == '#')
            return CKD_CONFIG_LINE_COMMENT;
        else if (line[i] == '=')
            eq_size++;
    }

    if (eq_size != 1)
        return CKD_CONFIG_LINE_JUNK;

    size_t token_cnt = 0;

    for (char *token = strtok(line, "="); token != 0;
         token = strtok(NULL, ",")) {
        if (token_cnt++ > 2)
            return CKD_CONFIG_LINE_JUNK;
    }

    return CKD_CONFIG_LINE_PARAM;
}

static bool config_key_check(char key[])
{
    size_t part_cnt = 0;
    char *key_parts[2] = {0};
    size_t i = 0;

    size_t params_cnt = sizeof(valid_params) / sizeof(valid_params[0]);
    size_t actions_cnt = sizeof(valid_actions) / sizeof(valid_actions[0]);

    for (char *token = strtok(key, "."); token != 0;
         token = strtok(NULL, ".")) {
        if (part_cnt++ > 2)
            return false;
        key_parts[i] = token;
        i++;
    }

    if (part_cnt == 1) {
        for (size_t i = 0; i < params_cnt; ++i) {
            if (strcmp(key, valid_params[i]) != 0) {
                if (i == (params_cnt - 1))
                    return false;
            }
            break;
        }
    }

    int evdev_code = libevdev_event_code_from_name(EV_KEY, key_parts[0]);
    if (evdev_code < 0)
        return false;

    for (size_t i = 0; i < actions_cnt; ++i) {
        if (strcmp(key_parts[1], valid_actions[i]) == 0) {
            return true;
        }
    }
    return false;
}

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

enum ckd_res ckd_config_open(FILE **file, struct ckd_err_stack *stack)
{
    const char *user_env = getenv("HOME");

    char path[4096];

    if (snprintf(path, sizeof(path), "%s/.config/clackd/clackd.conf",
                 user_env) < 0) {
        ckd_err_stack_push(stack, CKD_ERR_SET(errno, ckd_std_strerror_wrap));
        return CKD_ERR;
    }

    FILE *tmp_file = fopen(path, "r");

    if (!tmp_file) {
        ckd_err_stack_push(stack, CKD_ERR_SET(errno, ckd_std_strerror_wrap));
        return CKD_ERR;
    }

    *file = tmp_file;

    return CKD_OK;
}

enum ckd_res ckd_config_parse(struct ckd_config_map *map,
                              struct ckd_err_stack *stack)
{
    FILE *file = NULL;

    if (ckd_config_open(&file, stack) != CKD_OK) {
        ckd_err_stack_push(stack, CKD_ERR_SET(CKD_EOPEN, ckd_strerror));
        return CKD_ERR;
    }

    char *line = NULL;
    size_t cap = 0;
    char *key_parts[2] = {0};
    ssize_t nread;

    while ((nread = getline(&line, &cap, file)) != -1) {
        if (config_line_check(line) == CKD_CONFIG_LINE_JUNK) {
            printf("Junk found!\n");
            continue;
        }
    }

    enum ckd_res res = feof(file) && !ferror(file) ? CKD_OK : CKD_ERR;

    free(line);
    fclose(file);

    return res;
}
