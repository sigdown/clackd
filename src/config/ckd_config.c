#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>

#include "ckd_config.h"
#include "ckd_err.h"

#define OPT_COUNT 2
#define BACKEND_COUNT 3
#define ACT_COUNT 3

static const char *const opt_names[OPT_COUNT] = {
    [CKD_OPT_BACKEND] = "backend", [CKD_OPT_VOLUME] = "volume"};

static const char *const backend_names[BACKEND_COUNT] = {
    [CKD_BACKEND_AUTO] = "auto",
    [CKD_BACKEND_ALSA] = "alsa",
    [CKD_BACKEND_OSS] = "oss"};

static const char *const action_names[ACT_COUNT] = {
    [CKD_ACT_PRESS] = "press",
    [CKD_ACT_RELEASE] = "release",
    [CKD_ACT_REPEAT] = "repeat"};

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
        printf("%s\n", token);
        if (token_cnt++ > 2)
            return CKD_CONFIG_LINE_JUNK;
    }

    return CKD_CONFIG_LINE_PARAM;
}

static enum ckd_config_param_type config_param_check(char key[], char value[])
{
    int key_type = -1;

    for (size_t i = 0; i < sizeof(opt_names) / sizeof(opt_names[0]); ++i) {
        if (strcmp(key, opt_names[i]) == 0)
            key_type = i;
    }

    for (size_t i = 0; i < sizeof(backend_names) / sizeof(backend_names[0]);
         ++i) {
        if (strcmp(key, opt_names[i]) == 0)
            key_type = i;
    }

    for (size_t i = 0; i < sizeof(action_names) / sizeof(action_names[0]);
         ++i) {
        if (strcmp(key, opt_names[i]) == 0)
            key_type = i;
    }

    if (key_type == -1)
        return CKD_CONFIG_PARAM_INV;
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
    ssize_t nread;

    while ((nread = getline(&line, &cap, file)) != -1) {
        config_line_check(line);
    }

    enum ckd_res res = feof(file) && !ferror(file) ? CKD_OK : CKD_ERR;

    free(line);
    fclose(file);

    return res;
}
