#pragma once

#include "core/module.h"

class ChassisModule : public Module {
public:
    ChassisModule();
    int init() override;
    void update() override;
};

extern ChassisModule chassis_instance;
