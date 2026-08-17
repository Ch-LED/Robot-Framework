#include "log.h"
#include "hello_module.h"

int hello_init(void) {
    log_info("hello init ok");
    return 0;
}

void hello_update(void) {
    log_info("hello from robot");
}
