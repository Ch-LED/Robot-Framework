#pragma once

#include "core/module.h"

class GimbalModule : public Module {
public:
    GimbalModule();
    int init() override;
    void update() override;
};

extern GimbalModule gimbal_instance;
