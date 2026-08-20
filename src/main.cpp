#include <memory>

#include "config/robot_config.h"
#include "core/command.h"
#include "core/di_container.h"
#include "core/module_registry.h"
#include "utils/log.h"
#include "utils/logger.h"

// Module headers: including them (and referencing the global instances below)
// keeps their translation units linked, so their constructors auto-register them.
#include "app/chassis_module.h"
#include "app/gimbal_module.h"
#include "app/heartbeat_module.h"
#include "app/hello_module.h"
#include "app/led_indicator_module.h"
#include "app/shooter_module.h"

#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep((DWORD)(ms))
#else
#include <unistd.h>
#define sleep_ms(ms) usleep((ms) * 1000)
#endif

int main() {
    // Dependency injection: register the logging service under its interface.
    DIContainer::instance().register_service<ILogger>(std::make_shared<LogService>());

    // Referencing the instances ensures the linker keeps them; registration
    // already happened in their constructors.
    (void)&heartbeat_instance;
    (void)&hello_instance;
    (void)&chassis_instance;
    (void)&gimbal_instance;
    (void)&shooter_instance;
    (void)&led_indicator_instance;

    log_info("%s", g_config.robot_name);
    log_init();

    if (ModuleRegistry::instance().init_all() != 0) {
        return -1;
    }

    while (1) {
        command_poll();
        ModuleRegistry::instance().update_all();
        sleep_ms(g_config.tick_interval_ms);
    }
    return 0;
}
