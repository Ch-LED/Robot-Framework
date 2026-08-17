#include "utils/log.h"
#include "config/config.h"
#include "core/module_registry.h"
#include "core/command.h"
#include "core/event.h"

#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep((DWORD)(ms))
#else
#include <unistd.h>
#define sleep_ms(ms) usleep((ms) * 1000)
#endif

int main(void) {
    log_info("%s", g_config.robot_name);

    log_init();

    if (module_init_all() != 0) {
        return -1;
    }

    while (1) {
        command_poll();
        event_process();
        module_update_all();
        sleep_ms(g_config.tick_interval_ms);
    }
    return 0;
}
