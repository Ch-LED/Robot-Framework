#include "heartbeat_module.h"

#include "utils/log.h"

HeartbeatModule::HeartbeatModule() : Module("heartbeat") {}

int HeartbeatModule::init() {
    return 0;
}

void HeartbeatModule::update() {
    log_info("tick");
}

HeartbeatModule heartbeat_instance;
