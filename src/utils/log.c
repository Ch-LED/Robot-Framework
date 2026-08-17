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

static void handle_log_message(event_t *evt) {
    log_info("%s", evt->data);
}

static void handle_system_ping(event_t *evt) {
    log_info("pong");
}

void log_init(void) {
    event_subscribe(EVENT_LOG_MESSAGE, handle_log_message);
    event_subscribe(EVENT_SYSTEM_PING, handle_system_ping);
}
