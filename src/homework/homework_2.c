#include "utils/log.h"
#include "config/config.h"
#include "core/module.h"
#include "app/heartbeat_module.h"
#include "homework_module.h"

#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep((DWORD)(ms))
#else
#include <unistd.h>
#define sleep_ms(ms) usleep((ms) * 1000)
#endif

module_t modules[] = {
    { "heartbeat", heartbeat_init, heartbeat_update },
    // TODO: register homework_module in this array
};
int module_count = sizeof(modules) / sizeof(modules[0]);

int main(void) {
    // TODO: initialize every module in modules[]

    while (1) {
        // TODO: update every module in modules[]
        sleep_ms(g_config.tick_interval_ms);
    }
    return 0;
}
