#include "module_registry.h"

#include "utils/log.h"
#include "utils/scoped_timer.h"

Module::Module(const char* n) : name(n) {
    ModuleRegistry::instance().register_module(this);
}

ModuleRegistry& ModuleRegistry::instance() {
    static ModuleRegistry reg;
    return reg;
}

void ModuleRegistry::register_module(Module* m) {
    modules_.push_back(m);
}

int ModuleRegistry::init_all() {
    for (auto* m : modules_) {
        int ret = m->init();
        if (ret != 0) {
            log_error("init failed: %s, code=%d", m->name, ret);
            return -1;
        }
        log_info("init ok: %s", m->name);
    }
    return 0;
}

void ModuleRegistry::update_all() {
    for (auto* m : modules_) {
        ScopedTimer timer(m->name);
        m->update();
    }
}
