#ifndef CKD_EVENT_H
#define CKD_EVENT_H

#include <sys/poll.h>

#include "ckd_err.h"

struct ckd_audio_backend;

enum ckd_res ckd_evdev_handle(const struct pollfd *pollfd,
                              const struct ckd_audio_backend *backend,
                              struct ckd_err_stack *stack);

#endif
