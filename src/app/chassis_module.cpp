#include "chassis_module.h"

#include "config/robot_config.h"
#include "core/event.h"
#include "hw/chassis_hw.h"
#include "utils/log.h"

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

static void handle_set_twist(event_t* evt) {
    current_vx = clamp_speed(evt->vx);
    current_vy = clamp_speed(evt->vy);
    current_wz = clamp_speed(evt->wz);
    chassis_hw_set_twist(current_vx, current_vy, current_wz);
}

static void handle_estop(event_t* evt) {
    current_vx = current_vy = current_wz = 0.0f;
    chassis_hw_set_twist(0.0f, 0.0f, 0.0f);
    log_info("chassis estop, stopped");
}

ChassisModule::ChassisModule() : Module("chassis") {}

int ChassisModule::init() {
    event_subscribe(EVENT_CHASSIS_SET_TWIST, handle_set_twist);
    event_subscribe(EVENT_ESTOP, handle_estop);
    return 0;
}

void ChassisModule::update() {}

ChassisModule chassis_instance;
