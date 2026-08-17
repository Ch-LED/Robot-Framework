#include <stdio.h>
#include <string.h>

#include "utils/log.h"
#include "core/event.h"

static void handle_log_message(event_t *evt) {
    log_info("%s", evt->data);
}

static void handle_system_ping(event_t *evt) {
    log_info("pong");
}

int main(void) {
    event_subscribe(EVENT_LOG_MESSAGE, handle_log_message);
    event_subscribe(EVENT_SYSTEM_PING, handle_system_ping);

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
        } else if (strcmp(line, "system ping") == 0) {
            event_t evt = {0};
            evt.type = EVENT_SYSTEM_PING;
            event_publish(&evt);
        }

        event_process();
    }
    return 0;
}
