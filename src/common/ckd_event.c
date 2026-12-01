#include <fcntl.h>
#include <linux/input.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

#include "ckd_audio.h"
#include "ckd_err.h"
#include "ckd_event.h"

// it's just stub now, don't worry
enum ckd_res ckd_evdev_handle(struct pollfd *pollfd,
                              struct ckd_audio_backend *backend,
                              struct ckd_err_stack *stack)
{
    struct input_event ie;
    size_t ie_size = sizeof(struct input_event);

    ssize_t n = read(pollfd->fd, &ie, ie_size);

    if (n == -1 && errno != EAGAIN) {
        ckd_err_stack_push(stack, CKD_ERR_SET(errno, strerror));
        return CKD_ERR;
    }

    if ((size_t)n == ie_size) {
        if (ie.type == EV_KEY && ie.value == 1) {
            backend->ops->play(backend->audio_ctx);
        }
    } else {
        return CKD_OK;
    }

    return CKD_OK;
}
