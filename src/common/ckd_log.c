#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <sys/time.h>
#include <time.h>

#include "ckd_log.h"

static inline void
format_timeval(struct tm *tm, const struct timeval *tv, char *tbuf)
{
    localtime_r(&tv->tv_sec, tm);
    strftime(tbuf, CKD_TIME_BUF_SIZE, "%y-%m-%d %H:%M:%S", tm);
}

void ckd_event_log(const struct input_event *ie)
{
    char tbuf[CKD_TIME_BUF_SIZE];
    struct tm tm;

    format_timeval(&tm, &ie->time, tbuf);

    printf("[%s]", tbuf);
    printf("type=%d", ie->type);
    printf("code=%d", ie->code);
    printf("value=%d\n", ie->value);
}

void ckd_fault_log(enum ckd_err_dom dom, int errnum)
{
    fprintf(stderr, "%s\n", ckd_strdom(dom, errnum));
}    