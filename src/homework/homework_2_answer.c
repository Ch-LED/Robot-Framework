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
    { "homework", homework_init, homework_update },
};
int module_count = sizeof(modules) / sizeof(modules[0]);

int main(void) {
    for (int i = 0; i < module_count; i++) {
        int ret = modules[i].init();
        if (ret != 0) {
            log_error("init failed: %s, code=%d", modules[i].name, ret);
            return -1;
        }
        log_info("init ok: %s", modules[i].name);
    }
    while (1) {
        for (int i = 0; i < module_count; i++) {
            modules[i].update();
        }
        sleep_ms(g_config.tick_interval_ms);
    }
    return 0;
}
