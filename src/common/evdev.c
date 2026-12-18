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

#include "fd_pool.h"
#include "event.h"
#include "ctx.h"
#include "log.h"
#include "evdev.h"

/*
 * probably can be simplified
 */

int evdev_scan(struct ctx *ctx)
{
    DIR *dir = opendir("/dev/input/");

    if (!dir) {
        log_err(strerror(errno));
        return -1;
    }

    struct dirent *entry;
    struct stat st;

    while ((entry = readdir(dir)) != NULL) {
        if (strncmp(entry->d_name, "event", 5) != 0) {
            continue;
        }

        int fd = openat(dirfd(dir), entry->d_name, O_RDONLY | O_NONBLOCK);

        if ((fd = openat(dirfd(dir), entry->d_name, O_RDONLY | O_NONBLOCK)) ==
            -1) {
            continue;
        }

        int dev_stat = evdev_check(fd);

        if (dev_stat != 0) {
            goto out_cleanup;
        }

        struct pollfd pollfd = {.fd = fd, .events = POLLIN};
        struct ckd_fd_entry entry = {.type = FD_EVDEV, .handle = evdev_handle};

        if (ioctl(fd, EVIOCGNAME(sizeof(entry.opt.evdev.name)),
                  entry.opt.evdev.name) < 0) {
            strcpy(entry.opt.evdev.name, "Undefined input device");
        }

        if (fstat(fd, &st) != 0) {
            entry.opt.evdev.rdev = -1;
        }
        entry.opt.evdev.rdev = st.st_rdev;

        if (fd_pool_add(ctx, entry, pollfd) != 0) {
            log_err("Failed to add device to pool\n");
            
            close(fd);
            closedir(dir);
            return -1;
        }

        continue;

    out_cleanup:
        close(fd);
        continue;
    }

    closedir(dir);
    return -1;
}

int evdev_check(int fd)
{
    uint8_t evbit[EV_MAX / 8 + 1] = {0};
    uint8_t keybit[KEY_MAX / 8 + 1] = {0};

    if (ioctl(fd, EVIOCGBIT(0, sizeof(evbit)), evbit) == -1) {
        return -1;
    }

    if (EVDEV_CHECK_BIT(EV_KEY, evbit)) {
        if (ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(keybit)), keybit) == -1)
            return -1;
        if (EVDEV_CHECK_BIT(KEY_ENTER, keybit) ||
            EVDEV_CHECK_BIT(KEY_A, keybit) ||
            EVDEV_CHECK_BIT(KEY_SPACE, keybit) ||
            EVDEV_CHECK_BIT(KEY_LEFTSHIFT, keybit) ||
            EVDEV_CHECK_BIT(KEY_Z, keybit))
            return 0;
    }
    return -1;
}
