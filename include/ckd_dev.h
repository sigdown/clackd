#ifndef CKD_DEV_H
#define CKD_DEV_H

#include <stddef.h>

#include "ckd_log.h"

#define CKD_DEV_PATH_SIZE = 256;
#define CKD_DEV_NAME_SIZE = 128;

struct ckd_input_dev {
    int fd;
    char *path;
    const char *name;
};

struct ckd_dev_pool {
    struct ckd_input_dev *devs;
    size_t cap;
    size_t len;
};

void ckd_dev_pool_init(struct ckd_dev_pool *dp);

enum ckd_res ckd_dev_pool_add(struct ckd_dev_pool *dp, struct ckd_input_dev dev, struct ckd_err_stack *st);

void ckd_dev_pool_free(struct ckd_dev_pool *dp);

#endif