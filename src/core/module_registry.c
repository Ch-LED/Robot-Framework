#include "module.h"
#include "module_registry.h"
#include "utils/log.h"
#include "app/heartbeat_module.h"
#include "app/hello_module.h"
#include "app/chassis_app.h"
#include "app/gimbal_app.h"
#include "app/shooter_app.h"
#include "app/led_indicator_module.h"

module_t modules[] = {
    { "heartbeat", heartbeat_init, heartbeat_update },
    { "hello", hello_init, hello_update },
    { "chassis", chassis_init, chassis_update },
    { "gimbal", gimbal_init, gimbal_update },
    { "shooter", shooter_init, shooter_update },
    { "led_indicator", led_indicator_init, led_indicator_update },
};
int module_count = sizeof(modules) / sizeof(modules[0]);

int module_init_all(void) {
    for (int i = 0; i < module_count; i++) {
        int ret = modules[i].init();
        if (ret != 0) {
            log_error("init failed: %s, code=%d", modules[i].name, ret);
            return -1;
        }
        log_info("init ok: %s", modules[i].name);
    }
    return 0;
}

void module_update_all(void) {
    for (int i = 0; i < module_count; i++) {
        modules[i].update();
    }
}
