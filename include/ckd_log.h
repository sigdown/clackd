#ifndef CKD_LOG_H
#define CKD_LOG_H

#include <linux/input.h>

#include "ckd_err.h"
#include "ckd_fd_pool.h"

#define CKD_TIME_BUF_SIZE 32

void ckd_event_log(const struct input_event *ie, const struct ckd_fd_entry *fde);

void ckd_fault_log(const char *msg, enum ckd_err_dom dom, int errnum);

#endif
