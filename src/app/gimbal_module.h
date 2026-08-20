#pragma once

#include "core/module.h"
#include "gimbal_states.h"

class GimbalModule : public Module {
public:
    GimbalModule();
    int init() override;
    void update() override;

private:
    GimbalContext context_;
};

extern GimbalModule gimbal_instance;
