#pragma once

#include "core/module.h"

class HeartbeatModule : public Module {
public:
    HeartbeatModule();
    int init() override;
    void update() override;
};

extern HeartbeatModule heartbeat_instance;
