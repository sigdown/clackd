#ifndef CKD_LOG_H
#define CKD_LOG_H

#include <linux/input.h>

#include "ckd_fd_pool.h"

#define CKD_TIME_BUF_SIZE 32

void ckd_event_log(const struct input_event *event, const struct ckd_fd_entry *entry);

void ckd_fault_log(const char *msg, int errnum);

#endif
