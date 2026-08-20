#pragma once

#include <vector>

#include "module.h"

class ModuleRegistry {
public:
    static ModuleRegistry& instance();

    void register_module(Module* m);
    int init_all();
    void update_all();

private:
    ModuleRegistry() = default;
    std::vector<Module*> modules_;
};
