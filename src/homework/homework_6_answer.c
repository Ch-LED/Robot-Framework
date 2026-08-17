#include <stdio.h>
#include <string.h>

#include "utils/log.h"
#include "core/event.h"
#include "config/chassis_config.h"

static float clamp_speed(float v) {
    if (v > CHASSIS_MAX_SPEED) {
        return CHASSIS_MAX_SPEED;
    }
    if (v < -CHASSIS_MAX_SPEED) {
        return -CHASSIS_MAX_SPEED;
    }
    return v;
}

static void handle_set_twist(event_t *evt) {
    float vx = clamp_speed(evt->vx);
    float vy = clamp_speed(evt->vy);
    float wz = clamp_speed(evt->wz);

    log_info("chassis speed: vx=%.2f vy=%.2f wz=%.2f", vx, vy, wz);
}

int main(void) {
    event_subscribe(EVENT_CHASSIS_SET_TWIST, handle_set_twist);

    char line[128];
    float vx, vy, wz;
    while (1) {
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }
        line[strcspn(line, "\n")] = '\0';

        if (sscanf(line, "chassis set %f %f %f", &vx, &vy, &wz) == 3) {
            event_t evt = {0};
            evt.type = EVENT_CHASSIS_SET_TWIST;
            evt.vx = vx;
            evt.vy = vy;
            evt.wz = wz;
            event_publish(&evt);
        }

        event_process();
    }
    return 0;
}
