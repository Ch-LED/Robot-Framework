#include "gimbal_module.h"

#include "core/event.h"
#include "hw/gimbal_hw.h"
#include "utils/log.h"

typedef enum {
    GIMBAL_IDLE = 0,
    GIMBAL_TRACKING,
    GIMBAL_LOST,
    GIMBAL_RETURNING,
} gimbal_state_t;

static gimbal_state_t current_state = GIMBAL_IDLE;

static void handle_target_found(event_t* evt) {
    if (current_state != GIMBAL_TRACKING) {
        current_state = GIMBAL_TRACKING;
        log_info("gimbal -> TRACKING");
    }
}

static void handle_target_lost(event_t* evt) {
    if (current_state == GIMBAL_TRACKING) {
        current_state = GIMBAL_LOST;
        log_info("gimbal -> LOST");
    }
}

static void handle_return_done(event_t* evt) {
    if (current_state == GIMBAL_RETURNING) {
        current_state = GIMBAL_IDLE;
        log_info("gimbal -> IDLE");
    }
}

static void handle_estop(event_t* evt) {
    if (current_state != GIMBAL_IDLE && current_state != GIMBAL_RETURNING) {
        current_state = GIMBAL_RETURNING;
        log_info("gimbal estop, returning");
        event_t done = {0};
        done.type = EVENT_GIMBAL_RETURN_DONE;
        event_publish(&done);
    }
}

static void gimbal_update_impl() {
    switch (current_state) {
    case GIMBAL_LOST:
        log_info("target lost, returning to center");
        current_state = GIMBAL_RETURNING;
        gimbal_hw_set_angle(0.0f, 0.0f);
        {
            event_t done = {0};
            done.type = EVENT_GIMBAL_RETURN_DONE;
            event_publish(&done);
        }
        break;
    case GIMBAL_RETURNING:
        log_info("returning to center");
        break;
    default:
        break;
    }
}

GimbalModule::GimbalModule() : Module("gimbal") {}

int GimbalModule::init() {
    event_subscribe(EVENT_GIMBAL_TARGET_FOUND, handle_target_found);
    event_subscribe(EVENT_GIMBAL_TARGET_LOST, handle_target_lost);
    event_subscribe(EVENT_GIMBAL_RETURN_DONE, handle_return_done);
    event_subscribe(EVENT_ESTOP, handle_estop);
    return 0;
}

void GimbalModule::update() {
    gimbal_update_impl();
}

GimbalModule gimbal_instance;
