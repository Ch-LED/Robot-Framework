#include "log.h"
#include "config.h"
#include "module.h"
#include "heartbeat_module.h"
#include "hello_module.h"

#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep((DWORD)(ms))
#else
#include <unistd.h>
#define sleep_ms(ms) usleep((ms) * 1000)
#endif

module_t modules[] = {
    { "heartbeat", heartbeat_init, heartbeat_update },
    { "hello", hello_init, hello_update },
};
int module_count = sizeof(modules) / sizeof(modules[0]);

int main(void) {
    log_info("%s", g_config.robot_name);

    for (int i = 0; i < module_count; i++) {
        int ret = modules[i].init();
        if (ret != 0) {
            log_error("init failed: %s, code=%d", modules[i].name, ret);
            return -1;
        }
    }

    while (1) {
        for (int i = 0; i < module_count; i++) {
            modules[i].update();
        }
        sleep_ms(g_config.tick_interval_ms);
    }
    return 0;
}
