#include <stdio.h>
#include <string.h>

#include "command.h"
#include "utils/log.h"

void command_poll(void) {
    char line[128];
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return;
    }
    line[strcspn(line, "\n")] = '\0';

    if (strncmp(line, "log ", 4) == 0) {
        log_info("%s", line + 4);
    }
}
