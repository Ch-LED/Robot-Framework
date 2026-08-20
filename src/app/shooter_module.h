#pragma once

#include "core/module.h"
#include "shooter_states.h"

class ShooterModule : public Module {
public:
    ShooterModule();
    int init() override;
    void update() override;

private:
    ShooterContext context_;
};

extern ShooterModule shooter_instance;
