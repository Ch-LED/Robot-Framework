#pragma once

#include <memory>

#include "core/module.h"
#include "utils/logger.h"

class HelloModule : public Module {
public:
    HelloModule();
    int init() override;
    void update() override;

private:
    std::shared_ptr<ILogger> logger_;
};

extern HelloModule hello_instance;
