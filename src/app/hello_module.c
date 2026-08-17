#include "utils/log.h"
#include "hello_module.h"

int hello_init(void) {
    return 0;
}

void hello_update(void) {
    log_info("hello from robot");
}
