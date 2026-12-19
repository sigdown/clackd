#include <fcntl.h>
#include <linux/input.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

#include "audio.h"
#include "event.h"
#include "log.h"

int evdev_handle(const struct pollfd *pollfd,
                     const struct audio_backend *backend)
{
    struct input_event ie;
    size_t ie_size = sizeof(struct input_event);

    ssize_t n = read(pollfd->fd, &ie, ie_size);

    if (n == -1 && errno != EAGAIN) {
        log_err(strerror(errno));
        return -1;
    }

    if ((size_t)n == ie_size) {
        if (ie.type == EV_KEY && (ie.value == 1 || ie.value == 2)) {
            backend->ops.play(backend);
        }
    } else {
        return -1;
    }
    return -1;
}
