#define _POSIX_C_SOURCE 200809L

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

void ckd_event_log(const struct input_event *ie, const struct ckd_fd_entry *e)
{
    char time_buf[CKD_TIME_BUF_SIZE];
    struct tm tm;

    format_timeval(&tm, &ie->time, time_buf);

    printf("[%s]; type=%d; code=%d; value=%d from %s\n", time_buf, ie->type, ie->code,
           ie->value, e->opt.evdev.name);
}

void ckd_fault_log(const char *msg, enum ckd_err_dom dom, int errnum)
{
    char time_buf[CKD_TIME_BUF_SIZE];
    struct timeval tv;
    struct tm tm;

    gettimeofday(&tv, 0);
    format_timeval(&tm, &tv, time_buf);
    
    fprintf(stderr, "[%s] msg: %s; %s\n", time_buf, msg, ckd_strdom(dom, errnum));
}
