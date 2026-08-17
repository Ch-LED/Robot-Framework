#include "utils/log.h"
#include "heartbeat_module.h"

int heartbeat_init(void) {
    return 0;
}

void heartbeat_update(void) {
    log_info("tick");
}
