/* log.h */
#ifndef LOG_H
#define LOG_H

#include <linux/input.h>

extern int log_verb;

void log_err(const char *fmt, ...);
void log_dbg(const char *fmt, ...);

#endif
