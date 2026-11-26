#ifndef CKD_EVENT_H
#define CKD_EVENT_H

#include <sys/poll.h>

#include "ckd_err.h"
#include "ckd_fd_pool.h"

enum ckd_res ckd_inotify_handle(struct pollfd *pfd, struct ckd_fd_entry *fde);

enum ckd_res ckd_evdev_handle(struct pollfd *pfd,
                              struct ckd_fd_entry *fde,
                              struct ckd_err_stack *es);

#endif
