#include "hello_module.h"

#include "core/di_container.h"

HelloModule::HelloModule() : Module("hello") {}

int HelloModule::init() {
    logger_ = DIContainer::instance().resolve<ILogger>();
    return 0;
}

void HelloModule::update() {
    if (logger_) {
        logger_->info("hello from robot");
    }
}

HelloModule hello_instance;
