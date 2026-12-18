/* log.h */
#ifndef CKD_LOG_H
#define CKD_LOG_H

#include <linux/input.h>

extern int log_verb;

void log_err(const char *fmt, ...);
void log_dbg(const char *fmt, ...);

#endif
