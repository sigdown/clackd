/* log.c */
#include <stdarg.h>
#include <stdio.h>

#include "log.h"

static void emit(FILE *st, const char *fmt, va_list ap)
{
    vfprintf(st, fmt, ap);
    fputc('\n', st);
}

void log_err(const char *fmt, ...)
{
    va_list ap;
    
    va_start(ap, fmt);
    emit(stderr, fmt, ap);
    va_end(ap);
}

void log_dbg(const char *fmt, ...)
{
    va_list ap;
    
    if (!log_verb)
        return;
    va_start(ap, fmt);
    emit(stdout, fmt, ap);
    va_end(ap);
}
