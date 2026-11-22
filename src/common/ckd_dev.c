#include <linux/input-event-codes.h>
#define _POSIX_C_SOURCE 200809L

#include <linux/input.h>
#include <sys/ioctl.h>
#include <sys/poll.h>
#include <sys/types.h>
#include <sys/stat.h>

#include <errno.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <stdint.h>

#include "ckd_dev.h"

enum ckd_res ckd_dev_pool_init(struct ckd_dev_pool *dp,
                               size_t init_size,
                               struct ckd_err_stack *es)
{
    int code = 0;

    if (init_size == 0) {
        return CKD_ERR;
    }

    struct ckd_dev_meta *meta_tmp =
        malloc(sizeof(struct ckd_dev_meta) * init_size);

    if (!meta_tmp) {
        code = errno;

        ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, code));
        return CKD_ERR;
    }

    struct pollfd *fds_tmp = malloc(sizeof(struct pollfd) * init_size);

    if (!fds_tmp) {
        code = errno;

        ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, code));
        return CKD_ERR;
    }

    *dp = (struct ckd_dev_pool){
        .meta = meta_tmp,
        .fds = fds_tmp,
        .cap = init_size,
        .len = 0,
    };

    return CKD_OK;
}

enum ckd_res ckd_dev_pool_add(struct ckd_dev_pool *dp,
                              const struct pollfd pfd,
                              const struct ckd_dev_meta dm,
                              struct ckd_err_stack *es)
{
    int code = 0;

    if (dp->len == dp->cap) {
        size_t new_cap = dp->cap + 1;

        struct ckd_dev_meta *meta_tmp =
            realloc(dp->meta, sizeof(struct ckd_dev_meta) * new_cap);

        if (!meta_tmp) {
            code = errno;

            ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, code));
            return CKD_ERR;
        }

        dp->meta = meta_tmp;
        struct pollfd *fds_tmp =
            realloc(dp->fds, sizeof(struct pollfd) * new_cap);

        if (!fds_tmp) {
            code = errno;

            ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, code));
            return CKD_ERR;
        }

        dp->fds = fds_tmp;
        dp->cap = new_cap;
    }

    dp->meta[dp->len] = dm;
    dp->fds[dp->len] = pfd;
    dp->len += 1;

    return CKD_OK;
}

enum ckd_res ckd_dev_pool_scan(struct ckd_dev_pool *dp,
                               struct ckd_err_stack *es)
{
    int code = 0;
    DIR *dir = opendir("/dev/input/");

    if (!dir) {
        code = errno;

        ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, code));
        return CKD_ERR;
    }

    struct dirent *entry;
    struct stat st;

    int fd;
    bool dev_ok;

    while ((entry = readdir(dir)) != NULL) {
        if (strncmp(entry->d_name, "event", 5) != 0) {
            continue;
        }

        if ((fd = openat(dirfd(dir), entry->d_name, O_RDONLY)) == -1) {
            code = errno;
            continue;
        }

        struct pollfd pfd = {.fd = fd, .events = POLLIN};
        struct ckd_dev_meta meta;

        if (ioctl(fd, EVIOCGNAME(sizeof(meta.name)), meta.name) == -1) {
            goto out_cleanup;
        }

        if (ckd_dev_check(fd, &dev_ok) != CKD_OK) {
            goto out_cleanup;
        }

        if (!dev_ok) {
            goto out_cleanup;
        }

        if (fstat(fd, &st) == -1)
            meta.rdev = -1;
        meta.rdev = st.st_rdev;

        if (ckd_dev_pool_add(dp, pfd, meta, es) != CKD_OK) {
            ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_COMMON, CKD_ERR_DP_ADD));
            return CKD_ERR;
        }

        continue;

    out_cleanup:
        close(fd);
        continue;
    }

    closedir(dir);
    return CKD_OK;
}

enum ckd_res ckd_dev_check(int fd, bool *ok)
{
    uint8_t evbit[EV_MAX / 8 + 1] = {0};
    uint8_t keybit[KEY_MAX / 8 + 1] = {0};

    if (ioctl(fd, EVIOCGBIT(0, sizeof(evbit)), evbit) == -1) {
        return CKD_ERR;
    }

    if (CKD_DEV_CHECK_BIT(EV_KEY, evbit)) {
        if (ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(keybit)), keybit) == -1)
            return CKD_ERR;
        if (CKD_DEV_CHECK_BIT(KEY_ENTER, keybit) ||
            CKD_DEV_CHECK_BIT(KEY_A, keybit) ||
            CKD_DEV_CHECK_BIT(KEY_SPACE, keybit) ||
            CKD_DEV_CHECK_BIT(KEY_LEFTSHIFT, keybit) ||
            CKD_DEV_CHECK_BIT(KEY_Z, keybit) ||
            CKD_DEV_CHECK_BIT(BTN_LEFT, keybit) ||
            CKD_DEV_CHECK_BIT(BTN_LEFT, keybit)) {
            *ok = true;
            return CKD_OK;
        }
        *ok = false;
    }
    *ok = false;
    return CKD_OK;
}

void ckd_dev_pool_free(struct ckd_dev_pool *dp)
{
    for (size_t i = 0; i < dp->len; ++i) {
        struct pollfd *cur = &dp->fds[i];
        if (close(cur->fd) != 0)
            continue;
    }

    free(dp->fds);
    free(dp->meta);

    dp->fds = NULL;
    dp->meta = NULL;
    dp->cap = 0;
    dp->len = 0;
}
