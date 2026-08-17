#include "utils/log.h"
#include "core/event.h"
#include "chassis_app.h"

static float current_vx = 0.0f;
static float current_vy = 0.0f;
static float current_wz = 0.0f;

static void handle_set_twist(event_t *evt) {
    current_vx = evt->vx;
    current_vy = evt->vy;
    current_wz = evt->wz;
    log_info("chassis speed: vx=%.2f vy=%.2f wz=%.2f", current_vx, current_vy, current_wz);
}

int chassis_init(void) {
    event_subscribe(EVENT_CHASSIS_SET_TWIST, handle_set_twist);
    return 0;
}

void chassis_update(void) {
    // reserved for odometry and other periodic work
}
