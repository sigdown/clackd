#include <fcntl.h>
#include <linux/input.h>
#include <errno.h>
#include <unistd.h>

#include "ckd_event.h"
#include "ckd_err.h"
#include "ckd_fd_pool.h"
#include "ckd_log.h"

// this is stub to

enum ckd_res ckd_inotify_handle(struct pollfd *pfd, struct ckd_fd_entry *fde)
{
    return CKD_OK;
}

// it's just stub now, don't worry

enum ckd_res ckd_evdev_handle(struct pollfd *pfd, struct ckd_fd_entry *fde, struct ckd_err_stack *es)
{
    struct input_event ie;

    ssize_t n = read(pfd->fd, &ie, sizeof(struct input_event));

    if (n == -1 && errno != EAGAIN)
        return CKD_ERR;

    if (n == sizeof(struct input_event)) {
        if (ie.type == EV_KEY && ie.value == 1) {
            ckd_event_log(&ie, fde);
            fde->opt.evdev.on_click(fde->opt.evdev.ctx, es);   
        }
    } else {
        return CKD_OK;
    }

    return CKD_OK;
}    