#include "utils/log.h"
#include "core/event.h"
#include "chassis_app.h"
#include "hw/chassis_hw.h"
#include "config/chassis_config.h"

static float current_vx = 0.0f;
static float current_vy = 0.0f;
static float current_wz = 0.0f;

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
    current_vx = clamp_speed(evt->vx);
    current_vy = clamp_speed(evt->vy);
    current_wz = clamp_speed(evt->wz);
    chassis_hw_set_twist(current_vx, current_vy, current_wz);
}

static void handle_estop(event_t *evt) {
    current_vx = 0.0f;
    current_vy = 0.0f;
    current_wz = 0.0f;
    chassis_hw_set_twist(current_vx, current_vy, current_wz);
    log_info("chassis estop, stopped");
}

int chassis_init(void) {
    event_subscribe(EVENT_CHASSIS_SET_TWIST, handle_set_twist);
    event_subscribe(EVENT_ESTOP, handle_estop);
    return 0;
}

void chassis_update(void) {
    // reserved for odometry and other periodic work
}
