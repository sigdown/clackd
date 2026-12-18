#ifndef CKD_EVENT_H
#define CKD_EVENT_H

#include <sys/poll.h>

struct audio_backend;

int evdev_handle(const struct pollfd *pollfd,
                 const struct audio_backend *backend);

#endif
