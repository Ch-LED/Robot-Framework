#pragma once

#include "core/module.h"

class ShooterModule : public Module {
public:
    ShooterModule();
    int init() override;
    void update() override;
};

extern ShooterModule shooter_instance;
