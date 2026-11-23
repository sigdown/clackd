#define _POSIX_C_SOURCE 200809L

#include <linux/input.h>
#include <sys/ioctl.h>
#include <sys/poll.h>
#include <sys/types.h>
#include <sys/stat.h>

#include <errno.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>
#include <fcntl.h>
#include <stdint.h>

#include "ckd_dev.h"
#include "ckd_fd_pool.h"
#include "ckd_log.h"

enum ckd_res ckd_dev_scan(struct ckd_fd_pool *fdp,
                               struct ckd_err_stack *es)
{
    DIR *dir = opendir("/dev/input/");

    if (!dir) {
        ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, errno));
        return CKD_ERR;
    }

    struct dirent *entry;
    struct stat st;

    int fd;
    bool dev_ok;

    while ((entry = readdir(dir)) != NULL) {
        if (strncmp(entry->d_name, "event", 5) != 0) {
            ckd_fault_log("fault log", CKD_ERR_DOM_POSIX, errno);
            continue;
        }

        if ((fd = openat(dirfd(dir), entry->d_name, O_RDONLY)) == -1) {
            ckd_fault_log("fault log", CKD_ERR_DOM_POSIX, errno);
            continue;
        }

        if (ckd_dev_check(fd, &dev_ok) != CKD_OK) {
            ckd_fault_log("fault log", CKD_ERR_DOM_POSIX, errno);
            goto out_cleanup;
        }

        if (!dev_ok) {
            goto out_cleanup;
        }

        struct ckd_fd_entry entry = {
            .pfd =
                {
                    .fd = fd,
                    .events = POLLIN,
                },
            .type = CKD_FD_DEV,
        };

        if (ioctl(fd, EVIOCGNAME(sizeof(entry.opt.evdev.name)),
                  entry.opt.evdev.name) < 0) {
            ckd_fault_log("fault log", CKD_ERR_DOM_POSIX, errno);
            strcpy(entry.opt.evdev.name, "Undefined input device");
        }

        if (fstat(fd, &st) != 0) {
            entry.opt.evdev.rdev = -1;
            ckd_fault_log("fault log", CKD_ERR_DOM_POSIX, errno);
        }
        entry.opt.evdev.rdev = st.st_rdev;

        if (ckd_fd_pool_add(fdp, entry, es) != CKD_OK) {
            int dom = CKD_ERR_DOM_FDP;
            int err = CKD_ERR_FDP_ADD;
            
            ckd_err_push(es, CKD_ERR_INFO(dom, err));
            ckd_fault_log("fault log", dom, err);
                
            close(fd);
            closedir(dir);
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
