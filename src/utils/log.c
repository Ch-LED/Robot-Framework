#include <stdarg.h>
#include <stdio.h>

#include "log.h"

void log_info(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("[INFO] ");
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

void log_error(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("[ERROR] ");
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

void log_handle_event(event_t *evt) {
    switch (evt->type) {
    case EVENT_LOG_MESSAGE:
        log_info("%s", evt->data);
        break;
    case EVENT_SYSTEM_PING:
        log_info("pong");
        break;
    default:
        break;
    }
}
