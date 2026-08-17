#ifndef LOG_H
#define LOG_H

#include "core/event.h"

void log_info(const char *fmt, ...);
void log_error(const char *fmt, ...);
void log_init(void);

#endif
