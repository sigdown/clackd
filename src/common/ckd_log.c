#include <stdio.h>
#include <sys/time.h>
#include <time.h>

#include "ckd_log.h"

static inline void
format_timeval(struct tm *tm, const struct timeval *tv, char *time_buf)
{
    localtime_r(&tv->tv_sec, tm);
    strftime(time_buf, CKD_TIME_BUF_SIZE, "%y-%m-%d %H:%M:%S", tm);
}

void ckd_event_log(const struct input_event *event,
                   const struct ckd_fd_entry *entry)
{
    char time_buf[CKD_TIME_BUF_SIZE];
    struct tm tm;

    format_timeval(&tm, &event->time, time_buf);

    printf("[%s]; type=%d; code=%d; value=%d from %s\n", time_buf, event->type,
           event->code, event->value, entry->opt.evdev.name);
}
