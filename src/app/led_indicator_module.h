#pragma once

#include "core/module.h"

class LedIndicatorModule : public Module {
public:
    LedIndicatorModule();
    int init() override;
    void update() override;
};

extern LedIndicatorModule led_indicator_instance;
