#include <stdarg.h>
#include <stdio.h>

#include "log.h"
#include "logger.h"
#include "core/event.h"
#include "core/event_bus.h"

void log_info(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("[INFO] ");
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

void log_error(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("[ERROR] ");
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

void LogService::info(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("[INFO] ");
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

void LogService::error(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("[ERROR] ");
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

static void handle_log_message(const LogMessageEvent& evt) {
    log_info("%s", evt.message.c_str());
}

static void handle_system_ping(const SystemPingEvent& evt) {
    log_info("pong");
}

void log_init() {
    EventBus::instance().subscribe<LogMessageEvent>(handle_log_message);
    EventBus::instance().subscribe<SystemPingEvent>(handle_system_ping);
}
