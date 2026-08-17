#include "log.h"
#include "heartbeat_module.h"

int heartbeat_init(void) {
    log_info("heartbeat init ok");
    return 0;
}

void heartbeat_update(void) {
    log_info("tick");
}
