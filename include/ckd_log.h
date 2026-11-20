#ifndef CKD_LOG_H
#define CKD_LOG_H

#include <linux/input.h>

#include "ckd_err.h"

#define CKD_TBUF_SIZE 32

void ckd_event_log(const struct input_event *ie);

#endif