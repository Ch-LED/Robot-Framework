#include <stdio.h>
#include <string.h>

#include "utils/log.h"
#include "core/event.h"

static void handle_log_message(event_t *evt) {
    log_info("%s", evt->data);
}

// TODO: add a handler for EVENT_SYSTEM_PING that prints "pong"

int main(void) {
    event_subscribe(EVENT_LOG_MESSAGE, handle_log_message);
    // TODO: subscribe EVENT_SYSTEM_PING to your handler

    char line[128];
    while (1) {
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }
        line[strcspn(line, "\n")] = '\0';

        if (strncmp(line, "log ", 4) == 0) {
            event_t evt = {0};
            evt.type = EVENT_LOG_MESSAGE;
            strncpy(evt.data, line + 4, sizeof(evt.data) - 1);
            event_publish(&evt);
        }
        // TODO: recognize "system ping" and publish EVENT_SYSTEM_PING

        event_process();
    }
    return 0;
}
