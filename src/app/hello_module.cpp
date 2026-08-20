#include "hello_module.h"

#include "utils/log.h"

HelloModule::HelloModule() : Module("hello") {}

int HelloModule::init() {
    return 0;
}

void HelloModule::update() {
    log_info("hello from robot");
}

HelloModule hello_instance;
