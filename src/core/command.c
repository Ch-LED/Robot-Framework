#include <stdio.h>
#include <string.h>

#include "command.h"
#include "event.h"

void command_poll(void) {
    char line[128];
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return;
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
}
