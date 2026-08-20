#pragma once

#include "core/module.h"

class HelloModule : public Module {
public:
    HelloModule();
    int init() override;
    void update() override;
};

extern HelloModule hello_instance;
